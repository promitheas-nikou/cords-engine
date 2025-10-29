//
// Created by promitheas on 18/10/2025.
//

#include "CustomMutex.h"

void CustomMutex::Lock() {
    pthread_mutex_lock(&mutex);
}

bool CustomMutex::TryLock() {
    return !pthread_mutex_trylock(&mutex);
}

void CustomMutex::Unlock() {
    pthread_mutex_unlock(&mutex);
}
