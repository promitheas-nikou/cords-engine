//
// Created by promitheas on 18/10/2025.
//

#ifndef CORDS_ENGINE_CUSTOMMUTEX_H
#define CORDS_ENGINE_CUSTOMMUTEX_H
#include <pthread.h>

class CustomMutex {
private:
    pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
public:
    void Lock();
    bool TryLock();
    void Unlock();

    CustomMutex() = default;
};


#endif //CORDS_ENGINE_CUSTOMMUTEX_H