//
// Created by promitheas on 25/10/2025.
//

#include "SchedulerKernel.h"

#include "../World.h"

void SchedulerKernel::ScheduleTick() {
    size_t idx;
    for (idx=0;idx<number_of_workers;idx++) {
        task_queues[idx].lock();
    }
    idx=0;
    for (const auto& entry: world->chunk_clusters) {
        entry.second->ResetTargets();
        task_queues[idx++].push(SchedulerTask::make_cluster_tick(entry.second));
        if (idx>=number_of_workers)
            idx=0;
    }
    worker_finished_count=0;
    for (idx=0;idx<number_of_workers;idx++) {
        pthread_mutex_lock(&workers[idx]->worker_mutex);
        task_queues[idx].unlock();
        task_queues[idx].signal();
    }
    for (idx=0;idx<number_of_workers;idx++) {
        pthread_cond_wait(&workers[idx]->worker_cond, &workers[idx]->worker_mutex);
        pthread_mutex_unlock(&workers[idx]->worker_mutex);
    }
    // usleep(1000);
}
