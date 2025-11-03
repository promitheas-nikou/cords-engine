//
// Created by promitheas on 25/10/2025.
//

#ifndef CORDS_ENGINE_TASKQUEUE_H
#define CORDS_ENGINE_TASKQUEUE_H
#include <cstdio>
#include <queue>
#include <pthread.h>
#include <asm-generic/errno-base.h>

#include "SchedulerTask.h"


class TaskQueue {
private:
    std::queue<SchedulerTask> queue;
public:
    pthread_mutex_t mutex;
    pthread_mutexattr_t mutexattr;
    pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

    TaskQueue() {
        pthread_mutexattr_init(&mutexattr);
        pthread_mutexattr_settype(&mutexattr, PTHREAD_MUTEX_ERRORCHECK);
        pthread_mutex_init(&mutex, &mutexattr);
    }

    /**
     * Locks the queue, and retrieves the next task, releasing the queue before exiting
     * @return The next task, or NO_MORE_TASKS if the queue is empty
     */
    SchedulerTask GetNextTask() {
        pthread_mutex_lock(&mutex);
        if (queue.empty()) {
            pthread_mutex_unlock(&mutex);
            return SchedulerTask::make_no_more_tasks();
        }
        SchedulerTask task = queue.front();
        queue.pop();
        pthread_mutex_unlock(&mutex);
        return task;
    }
    bool Empty() {
        pthread_mutex_lock(&mutex);
        const bool r = queue.empty();
        pthread_mutex_unlock(&mutex);
        return r;
    }
    void Push(const SchedulerTask &task) {
        queue.push(task);
    }

    ~TaskQueue() {
        pthread_mutexattr_destroy(&mutexattr);
        pthread_mutex_destroy(&mutex);
        pthread_cond_destroy(&cond);
    }

};


#endif //CORDS_ENGINE_TASKQUEUE_H