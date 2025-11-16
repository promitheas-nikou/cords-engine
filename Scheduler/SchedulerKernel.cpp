//
// Created by promitheas on 25/10/2025.
//

#include "SchedulerKernel.h"

#include "../World.h"

void SchedulerKernel::ScheduleChunkCreateArea(uint64_t startx, uint64_t starty, uint64_t startz, uint64_t endx,
    uint64_t endy, uint64_t endz) {
    size_t idx=0;
    for (uint64_t z = startz; z < endz; z++) {
        for (uint64_t y = starty; y < endy; y++) {
            for (uint64_t x = startx; x < endx; x++) {
                task_queues[idx++].Push(SchedulerTask::make_chunk_gen({x,y,z}));
                if (idx>=number_of_workers)
                    idx=0;
            }
        }
    }
    for (idx=0;idx<number_of_workers;idx++) {
        pthread_cond_broadcast(&task_queues[idx].cond);
        pthread_mutex_unlock(&task_queues[idx].mutex);
    }
}

void SchedulerKernel::ScheduleTick() {
    size_t idx;
    for (idx=0;idx<number_of_workers;idx++) {
        pthread_mutex_lock(&task_queues[idx].mutex);
    }
    idx=0;
    for (const auto& entry: world->chunk_clusters) {
        entry.second->ResetTargets();
        task_queues[idx++].Push(SchedulerTask::make_cluster_tick(entry.second));
        if (idx>=number_of_workers)
            idx=0;
    }
    for (idx=0;idx<number_of_workers;idx++) {
        pthread_cond_broadcast(&task_queues[idx].cond);
        pthread_mutex_unlock(&task_queues[idx].mutex);
    }
    // usleep(1000);
}

void SchedulerKernel::AwaitAllWorkers() const {
    for (size_t idx=0;idx<number_of_workers;idx++) {
        pthread_mutex_lock(&workers[idx]->worker_mutex);
        if (workers[idx]->status != SchedulerWorker::WAITING_TASKS || !task_queues[idx].Empty())
            pthread_cond_wait(&workers[idx]->worker_cond, &workers[idx]->worker_mutex);
        pthread_mutex_unlock(&workers[idx]->worker_mutex);
    }
}

SchedulerKernel::SchedulerKernel(size_t workers_num): number_of_workers(workers_num), worker_finished_count(0), world{nullptr} {
    task_queues = new TaskQueue[workers_num];
    workers = new SchedulerWorker *[workers_num];
    for (size_t i = 0; i < workers_num; i++) {
        workers[i] = new SchedulerWorker(this, i);
    }
    for (size_t i = 0; i < workers_num; i++) {
        //securing worker
        pthread_mutex_lock(&workers[i]->worker_mutex);
        workers[i]->SpawnThread();
        //worker will try to lock, but will wait for us
        pthread_cond_wait(&workers[i]->worker_cond, &workers[i]->worker_mutex);
        //lock released, worker locking initializing, and signaling when done
        pthread_mutex_unlock(&workers[i]->worker_mutex);
        //worker done, and we have reclaimed and released
    }
}
