//
// Created by promitheas on 17/10/2025.
//

#include "WorldChunk.h"

#include "WorldBlock.h"
#include "Blocks/TestingBlocks.h"

bool WorldChunk::TryLockMutex() {
    return atomic_exchange_explicit(&this->mutex, 1, memory_order_acquire)==0;
}

void WorldChunk::UnlockMutex() {
    atomic_store_explicit(&this->mutex, 0, memory_order_release);
}

void WorldChunk::Serialize(SerialWriter *writer) const {
    for (size_t i=0;i<total_size;++i) {
        if (blocks[i])
            blocks[i]->Serialize(writer);
        else
            writer->write_uint32(0);
    }
}

void WorldChunk::Generate() {
    size_t x = 4;
    for (size_t i=0;i<x;++i) {
        blocks[i] = WorldBlockFactory::Generate(TestingBlock::ID,{0,0,0});
        tick_blocks.insert(blocks[i]);
    }
    for (size_t i=x;i<total_size;++i)
        blocks[i]=WorldBlockFactory::Generate(1,{0,0,0});
}

WorldChunk::WorldChunk(const Coords& coords): chunk_coords{coords}, prng(coords.hash()) {
    // this->Generate();
}
