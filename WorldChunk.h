//
// Created by promitheas on 17/10/2025.
//

#ifndef CORDS_ENGINE_WORLDCHUNK_H
#define CORDS_ENGINE_WORLDCHUNK_H

#include <stdint.h>
#include <set>
#include <pthread.h>

#include "Coords.h"
#include "Serializer/SerialWriter.h"
class WorldBlock;

#define WORLDCHUNK_X_SIZE 16
#define WORLDCHUNK_Y_SIZE 16
#define WORLDCHUNK_Z_SIZE 16
#define WORLDCHUNK_BLOCK_COUNT (WORLDCHUNK_X_SIZE * WORLDCHUNK_Y_SIZE * WORLDCHUNK_Z_SIZE)

class WorldChunk {
private:
    pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
public:
    Coords chunk_coords;
    static constexpr size_t x_size = 16;
    static constexpr size_t y_size = 16;
    static constexpr size_t z_size = 16;
    static constexpr size_t total_size = x_size * y_size * z_size;
    //uint64_t last_tick;
    // xsize*ysize*z+xsize*y+x
    WorldBlock* blocks[total_size];

    std::set<WorldBlock*> tick_blocks;

    bool TryLockMutex();
    void UnlockMutex();

    void AddTickBlock(WorldBlock* block) {
        tick_blocks.insert(block);
    }

    void RemoveTickBlock(WorldBlock* block) {
        tick_blocks.erase(block);
    }

    void Serialize(const SerialWriter *writer) const;

    void Generate();

    explicit WorldChunk(const Coords& coords);


};


#endif //CORDS_ENGINE_WORLDCHUNK_H