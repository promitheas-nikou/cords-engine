//
// Created by promitheas on 25/10/2025.
//

#ifndef CORDS_ENGINE_SCHEDULERWORKER_H
#define CORDS_ENGINE_SCHEDULERWORKER_H
#include <cstddef>
#include <pthread.h>
#include <set>

#include "../WorldChunk.h"

class WorldChunk;
class WorldChunkCluster;
class SchedulerKernel;

class SchedulerWorker {
private:
    std::set<WorldChunk*> secured_chunks;
    static constexpr size_t max_runs = 3;
    static void* ThreadInit(void* arg);
    void WorkerLoop();
    bool TickChunk(WorldChunk *chunk);
    WorldChunkCluster * TickCluster(WorldChunkCluster * cluster);
    [[nodiscard]] size_t _next_queue(size_t nid) const;
    void AwaitNewTasks();
public:
    enum WorkerStatus: uint8_t {
        WAITING_TASKS = 0,
        TASKS_FINISHED = 1,
        WORKING = 2
    };
    WorkerStatus status;
    pthread_mutex_t worker_mutex = PTHREAD_MUTEX_INITIALIZER;
    pthread_cond_t worker_cond = PTHREAD_COND_INITIALIZER;
    pthread_t thread;
    SchedulerKernel* kernel;
    size_t id;
    atomic_bool continue_noncritical;

    bool TryLockChunk(WorldChunk *const chunk) {
        if (chunk->TryLockMutex()) {
            secured_chunks.insert(chunk);
            return true;
        }
        return false;
    }

    void ReleaseChunks() {
        for (WorldChunk *chunk : secured_chunks) {
            chunk->UnlockMutex();
        }
        secured_chunks.clear();
    }
    void SpawnThread();
    SchedulerWorker(SchedulerKernel* kernel, size_t id);
};


#endif //CORDS_ENGINE_SCHEDULERWORKER_H