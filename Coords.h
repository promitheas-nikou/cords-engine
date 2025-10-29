//
// Created by promitheas on 23/10/2025.
//

#ifndef HYPERFACTORY_COORDS_H
#define HYPERFACTORY_COORDS_H
#include <cstdint>
#include <cstring>


class Coords {
public:
    uint64_t x, y, z;
    Coords(uint64_t x, uint64_t y, uint64_t z) : x(x), y(y), z(z) {}
    bool operator==(const Coords &other) const {
        return x == other.x && y == other.y && z == other.z;
    }

    struct Hash {
        size_t operator()(const Coords &k) const {
            const uint64_t h1 = k.x * 0x9e3779b97f4a7c15;
            const uint64_t h2 = k.y * 0x9e3779b97f4a7c15;
            const uint64_t h3 = k.z * 0x9e3779b97f4a7c15;
            return h1^h2^h3;
        };
    };
    Coords() = default;
};

#endif //HYPERFACTORY_COORDS_H