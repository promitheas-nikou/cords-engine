//
// Created by promitheas on 17/10/2025.
//

#include "WorldChunk.h"

#include "WorldBlock.h"

bool WorldChunk::TryLockMutex() {
    return pthread_mutex_trylock(&mutex);
}

void WorldChunk::UnlockMutex() {
    pthread_mutex_unlock(&mutex);
}

void WorldChunk::Serialize(const SerialWriter *writer) const {
    for (size_t i=0;i<total_size;++i) {
        if (blocks[i])
            blocks[i]->Serialize(writer);
        else
            writer->write_uint32(0);
    }
}

void WorldChunk::Generate() {
    for (size_t i=0;i<total_size;++i)
        blocks[i]=WorldBlockFactory::Generate(1,Coords(0,0,0));
}

WorldChunk::WorldChunk(const Coords& coords): chunk_coords{coords} {
    this->Generate();
}
