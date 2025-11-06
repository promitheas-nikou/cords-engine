//
// Created by promitheas on 18/10/2025.
//

#ifndef CORDS_ENGINE_WORLDCHUNKCLUSTER_H
#define CORDS_ENGINE_WORLDCHUNKCLUSTER_H
#include <cstring>
#include <cstdint>

#include "Coords.h"

class WorldChunk;

class WorldChunkCluster {
public:
    constexpr static uint64_t x_2power = 3;
    constexpr static uint64_t y_2power = 2;
    constexpr static uint64_t z_2power = 3;
    constexpr static uint64_t x_size = 1<<x_2power;
    constexpr static uint64_t y_size = 1<<y_2power;
    constexpr static uint64_t z_size = 1<<z_2power;
    constexpr static uint64_t x_bitmask = x_size-1;
    constexpr static uint64_t y_bitmask = y_size-1;
    constexpr static uint64_t z_bitmask = z_size-1;
    constexpr static uint64_t x_coord_offset = 0;
    constexpr static uint64_t y_coord_offset = x_coord_offset+x_2power;
    constexpr static uint64_t z_coord_offset = y_coord_offset+y_2power;
    constexpr static uint64_t total_size = 1<<(x_2power+y_2power+z_2power);

    WorldChunk* chunks[total_size];
    WorldChunk* targets[total_size];
    uint64_t remaining_targets;
    void ResetTargets() {
        memcpy(targets, chunks, sizeof(targets));
        remaining_targets = total_size;
    }
    static uint64_t ConvertCoords(Coords c) {
        return
            ((c.x&x_bitmask)<<x_coord_offset)|
            ((c.y&y_bitmask)<<y_coord_offset)|
            ((c.z&z_bitmask)<<z_coord_offset);
    }
};


#endif //CORDS_ENGINE_WORLDCHUNKCLUSTER_H