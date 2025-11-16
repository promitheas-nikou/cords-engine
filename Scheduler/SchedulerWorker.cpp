//
// Created by promitheas on 25/10/2025.
//

#include "SchedulerWorker.h"

#include "SchedulerKernel.h"

#include "../WorldBlock.h"
#include "../Debug/DebugTimer.h"
#include "../World.h"

void * SchedulerWorker::ThreadInit(void *arg) {
    SchedulerWorker* self = static_cast<SchedulerWorker *>(arg);
    pthread_mutex_lock(&self->worker_mutex);
    self->status = WORKING;
    pthread_cond_broadcast(&self->worker_cond);
    pthread_mutex_unlock(&self->worker_mutex);
    self->WorkerLoop();
    return nullptr;
}

void SchedulerWorker::WorkerLoop() {
    while (true) {
        TaskQueue* cur_queue = &kernel->task_queues[this->id];
        SchedulerTask task = cur_queue->GetNextTask();
        // printf("tasks left %d\n",cur_queue->tasks_count());
        // debug_printdiff("locking");
        WorldChunk * chunk;
        Coords c;
        switch (task.type) {
            case SchedulerTask::DO_NOTHING:
                break;
            case SchedulerTask::CHUNK_GEN:
                c = task.payload.gen.chunk_coords;
                chunk = new WorldChunk(c);
                chunk->Generate();
                kernel->world->PutNewChunk(c,chunk);
                break;
            case SchedulerTask::CLUSTER_TICK:
                this->TickCluster(task.payload.tick.cluster);
                break;
            case SchedulerTask::NO_MORE_TASKS:
                AwaitNewTasks();
                break;
            default:
                //ERROR
                break;
        }
    }
}

void __TEST_EXTRA_WORK() {
    volatile uint32_t p=1;
    for (uint32_t i=1;i<1000;++i)
        p*=i;
}

bool SchedulerWorker::TickChunk(WorldChunk *const chunk) {
    // return true;
    if (!TryLockChunk(chunk))
        return false;
    // printf("Ticking %p\n",chunk);
    // __TEST_EXTRA_WORK();
    //prepare
    for (const WorldBlock * const block: chunk->tick_blocks) {
        if (!block->PrepareTick(this))
            return false;
    }

    //execute

    //MAY NOT FAIL AFTER THIS POINT
    // int p=0;
    // for (int i=0;i<20000;i++)
    //     p*=i;
    for (WorldBlock * const block: chunk->tick_blocks) {
        block->Tick(this);
    }

    return true;
}

WorldChunkCluster * SchedulerWorker::TickCluster(WorldChunkCluster * const cluster) {
    // printf("Cluster: %p\n", cluster);
    size_t fails = cluster->remaining_targets;
    size_t total;

    for (size_t round = 0; round < max_runs; round++) {
        total = fails;
        fails = 0;

        for (size_t current_idx=0;current_idx<total;current_idx++) {
            WorldChunk* const chunk = cluster->targets[current_idx];
            if (chunk==nullptr)
                continue;
            if (!this->TickChunk(chunk))
                cluster->targets[fails++] = chunk;

            this->ReleaseChunks();
        }
    }
    cluster->remaining_targets = fails;
    return nullptr;
}

size_t SchedulerWorker::_next_queue(size_t nid) const {
    nid++;
    if (nid>=kernel->number_of_workers)
        nid=0;
    return nid;
}

/**
 * Synchronization:
 * Kernel = K
 * Worker = W
 * W: lock queue
 * W: signal K
 * W: unlock self
 * K: worker done (-> await other worker)
 * W: wait queue
 * K: all operations done, requeueing
 * K: lock, signal, unlock queue
 * W: resume and unlock queue
 * W: lock self (dont care if kernel beats us or not)
 */
void SchedulerWorker::AwaitNewTasks() {
    TaskQueue* queue = &kernel->task_queues[id];

    //secure queue
    pthread_mutex_lock(&queue->mutex);
    //signal own work done
    pthread_cond_signal(&worker_cond);
    //if kernel was waiting on cond, will now wait on lock
    this->status = WAITING_TASKS;
    pthread_mutex_unlock(&worker_mutex);
    //in ANY kernel wakeup here!

    //wait on queue
    //kernel cant interrupt because we have lock
    pthread_cond_wait(&queue->cond, &queue->mutex);
    //releasing lock and waiting
    pthread_mutex_unlock(&queue->mutex);

    //restart own work
    pthread_mutex_lock(&worker_mutex);
    status = WORKING;
    //maybe kernel will have locked already -> waiting on cond
    //otherwise, waiting on lock
}

/**
 * Synchronization:
 * Kernel = K
 * Worker = W
 * K: lock
 * W: spawn
 * K: wait
 * W: lock
 * W: signal
 * W: READY
 * W: unlock
 * K: READY
 */
void SchedulerWorker::SpawnThread() {
    pthread_create(&thread, nullptr, &SchedulerWorker::ThreadInit, this);
}

SchedulerWorker::SchedulerWorker(SchedulerKernel *kernel, size_t id): kernel(kernel), id(id), thread{} {
}
