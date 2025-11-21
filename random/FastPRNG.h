//
// Created by promitheas on 20/11/2025.
//

#ifndef CORDS_ENGINE_FASTPRNG_H
#define CORDS_ENGINE_FASTPRNG_H
#include <cstdint>


/**
 * *NOT* thread safe
 */
class FastPRNG {
private:
    uint64_t state;
public:
    void shuffle();
    uint64_t current() const;
    uint64_t next();
    FastPRNG(uint64_t seed);
};


#endif //CORDS_ENGINE_FASTPRNG_H