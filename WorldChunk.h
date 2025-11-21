//
// Created by promitheas on 17/10/2025.
//

#ifndef CORDS_ENGINE_WORLDCHUNK_H
#define CORDS_ENGINE_WORLDCHUNK_H

#include <stdint.h>
#include <set>
#include <pthread.h>
#include <stdatomic.h>

#include "Coords.h"
#include "WorldBlock.h"
#include "random/FastPRNG.h"
#include "Serializer/SerialWriter.h"
class WorldBlock;

#define WORLDCHUNK_X_SIZE 16
#define WORLDCHUNK_Y_SIZE 16
#define WORLDCHUNK_Z_SIZE 16
#define WORLDCHUNK_BLOCK_COUNT (WORLDCHUNK_X_SIZE * WORLDCHUNK_Y_SIZE * WORLDCHUNK_Z_SIZE)

class WorldChunk {
private:
    atomic_int8_t mutex;
    FastPRNG prng;
public:
    Coords chunk_coords;
    static constexpr size_t RANDOM_TICK_COUNT = 3;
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

    void RandomTick() {
        uint32_t ticked[RANDOM_TICK_COUNT];
        uint32_t choice;
        for (uint32_t i=0;i<RANDOM_TICK_COUNT;++i) {
            bool repeat;
            do {
                repeat = false;
                choice = prng.next();
                for (uint32_t j=0;j<i;++j) {
                    if (ticked[j] == choice) {
                        repeat = true;
                        break;
                    }
                }
            } while (repeat);
            ticked[i] = choice;
        }
        for (uint32_t i=0;i<RANDOM_TICK_COUNT;++i) {
            blocks[ticked[i]]->RandomTick();
        }
    }

    void RemoveTickBlock(WorldBlock* block) {
        tick_blocks.erase(block);
    }

    void Serialize(SerialWriter *writer) const;

    void Generate();

    explicit WorldChunk(const Coords& coords);


};


#endif //CORDS_ENGINE_WORLDCHUNK_H