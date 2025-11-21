//
// Created by promitheas on 20/11/2025.
//

#include "FastPRNG.h"

uint64_t FastPRNG::next() {
    shuffle();
    return current();
}

FastPRNG::FastPRNG(uint64_t seed): state(seed) {
    shuffle();
}

void FastPRNG::shuffle() {
    state ^= state >> 12;
    state ^= state << 7;
    state *= 0x7d819f00f1983f1a;
}

uint64_t FastPRNG::current() const {
    return state;
}
