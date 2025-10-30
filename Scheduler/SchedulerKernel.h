//
// Created by promitheas on 25/10/2025.
//

#ifndef HYPERFACTORY_SCHEDULERKERNEL_H
#define HYPERFACTORY_SCHEDULERKERNEL_H
#include <cstddef>
#include <cstdint>

#include "SchedulerWorker.h"
#include "TaskQueue.h"
class World;

class SchedulerKernel {
private:
    pthread_mutex_t worker_count_mutex = PTHREAD_MUTEX_INITIALIZER;
    size_t worker_finished_count;
public:
    size_t number_of_workers;
    SchedulerWorker** workers;
    World* world;
    TaskQueue* task_queues;

    void ScheduleChunkCreateArea();
    void ScheduleTick();

    void AwaitAllWorkers() const;

    explicit SchedulerKernel(size_t workers_num);

    ~SchedulerKernel() {
        delete[] task_queues;
        for (size_t i=0; i<number_of_workers; i++)
            delete workers[i];
        operator delete[] (workers);
    }
};


#endif //HYPERFACTORY_SCHEDULERKERNEL_H