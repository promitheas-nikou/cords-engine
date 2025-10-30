//
// Created by promitheas on 25/10/2025.
//

#include "SchedulerWorker.h"

#include "SchedulerKernel.h"

#include "../WorldBlock.h"
#include "../Debug/DebugTimer.h"

void * SchedulerWorker::ThreadInit(void *arg) {
    SchedulerWorker* self = static_cast<SchedulerWorker *>(arg);
    self->WorkerLoop();
    return nullptr;
}
std::vector<double> start;
std::vector<double> pop;
std::vector<double> process;

double get_time() {
   timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}
void printdiff(const char *str);
void SchedulerWorker::WorkerLoop() {
    size_t cur_id = this->id;
    while (true) {
        TaskQueue* cur_queue = &kernel->task_queues[cur_id];
        debug_mark_time();
        SchedulerTask task = cur_queue->locknpop();
        // printf("tasks left %d\n",cur_queue->tasks_count());
        // debug_printdiff("locking");

        switch (task.type) {
            case SchedulerTask::DO_NOTHING:
                break;
            case SchedulerTask::CHUNK_GEN:
                //TODO!!!!!!
                break;
            case SchedulerTask::CLUSTER_TICK:
                this->TickCluster(task.payload.tick.cluster);
                break;
            case SchedulerTask::NO_MORE_TASKS:
                kernel->WorkerStopping(id);
                cur_queue->locknwait();
                kernel->WorkerStarting(id);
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
    if (!TryLockChunk(chunk))
        return false;
    // printf("Ticking %p\n",chunk);
    __TEST_EXTRA_WORK();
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
    // printf("Got new target %p!\n",cluster);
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

void SchedulerWorker::SpawnThread() {
    pthread_create(&thread, nullptr, &SchedulerWorker::ThreadInit, this);
}

SchedulerWorker::SchedulerWorker(SchedulerKernel *kernel, size_t id): kernel(kernel), id(id), thread{} {
}
