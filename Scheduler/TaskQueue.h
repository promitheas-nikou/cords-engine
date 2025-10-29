//
// Created by promitheas on 25/10/2025.
//

#ifndef HYPERFACTORY_TASKQUEUE_H
#define HYPERFACTORY_TASKQUEUE_H
#include <cstdio>
#include <queue>
#include <pthread.h>
#include <asm-generic/errno-base.h>

#include "SchedulerTask.h"


class TaskQueue {
private:
    pthread_mutex_t mutex;
    pthread_mutexattr_t mutexattr;
    pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
    std::queue<SchedulerTask> queue;
public:

    TaskQueue() {
        pthread_mutexattr_init(&mutexattr);
        pthread_mutexattr_settype(&mutexattr, PTHREAD_MUTEX_ERRORCHECK);
        pthread_mutex_init(&mutex, &mutexattr);
    }
    void lock() {
        // printf("QUEUE LOCKING!\n");
        // fflush(stdout);
        int a;
        // while (a=pthread_mutex_trylock(&mutex))
        //         printf("ERROR: %s\n",strerror(a));
        pthread_mutex_lock(&mutex);
        // printf("QUEUE LOCKED!\n");
    }

    void unlock() {
        pthread_mutex_unlock(&mutex);
        // printf("QUEUE UNLOCKED!\n");
        // fflush(stdout);
    }

    void wait() {
        pthread_cond_wait(&cond, &mutex);
    }

    void locknwait() {
        lock();
        wait();
        unlock();
    }

    void signal() {
        pthread_cond_broadcast(&cond);
    }

    /**
     * NOT THREAD SAFE, HANDLE LOCKING AND UNLOCKING YOURSELF
     */
    void push(SchedulerTask task) {
        queue.push(task);
    }

    /**
     * NOT THREAD SAFE, HANDLE LOCKING AND UNLOCKING YOURSELF
     */
    SchedulerTask pop() {
        if (queue.empty())
            return SchedulerTask::make_no_more_tasks();
        SchedulerTask task = queue.front();
        queue.pop();
        return task;
    }

    /**
     * THREAD SAFE
     */
    void locknpush(SchedulerTask task) {
        lock();
        push(task);
        unlock();
    }

    /**
     * THREAD SAFE
     */
    SchedulerTask locknpop() {
        lock();
        SchedulerTask task = pop();
        unlock();
        return task;
    }

    bool is_empty() const {
        return queue.empty();
    }

    size_t tasks_count() const {
        return queue.size();
    }

    void wait_if_empty() {
        lock();
        if (is_empty())
            wait();
        unlock();
    }
};


#endif //HYPERFACTORY_TASKQUEUE_H