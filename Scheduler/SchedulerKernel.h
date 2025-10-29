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

    void WorkerStopping(size_t id) {
        pthread_mutex_lock(&workers[id]->worker_mutex);
        pthread_cond_broadcast(&workers[id]->worker_cond);
        pthread_mutex_unlock(&workers[id]->worker_mutex);
    }

    void WorkerStarting(size_t id) {
        // pthread_mutex_lock(&worker_count_mutex);
        // printf("Starting! %lu\n",id);
        //worker_finished_count--;
        // pthread_mutex_unlock(&worker_count_mutex);
    }

    SchedulerKernel(size_t workers_num): number_of_workers(workers_num), worker_finished_count(0) {
        task_queues = new TaskQueue[workers_num];
        workers = new SchedulerWorker *[workers_num];
        for (size_t i = 0; i < workers_num; i++) {
            workers[i] = new SchedulerWorker(this, i);
        }
        for (size_t i = 0; i < workers_num; i++) {
            workers[i]->SpawnThread();
        }
        usleep(50000);
    }

    ~SchedulerKernel() {
        delete[] task_queues;
        for (size_t i=0; i<number_of_workers; i++)
            delete workers[i];
        operator delete[] (workers);
    }
};


#endif //HYPERFACTORY_SCHEDULERKERNEL_H