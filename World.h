//
// Created by promitheas on 18/10/2025.
//

#ifndef HYPERFACTORY_WORLD_H
#define HYPERFACTORY_WORLD_H
#include <cstdint>
#include <queue>
#include <set>
#include <pthread.h>
#include <unordered_map>

#include "Coords.h"
#include "Scheduler/SchedulerKernel.h"

class WorldChunk;
class WorldSimulationWorker;
class WorldChunkCluster;
#define N_BITS(N) ((1<<N) - 1)
class World {
public:
    typedef Coords ChunkId;

    std::unordered_map<ChunkId,WorldChunk*,Coords::Hash> chunks;
    std::unordered_map<ChunkId,WorldChunkCluster*,Coords::Hash> chunk_clusters;

    SchedulerKernel* kernel;

    void TickWorld();
    void InitializeKernel(size_t workers);
    void Generate(size_t workers, int64_t startx, int64_t starty, int64_t startz, int64_t endx, int64_t endy, int64_t endz);
    void SortChunkToCluster(int64_t x, int64_t y, int64_t z, WorldChunk* chunk);
    World() = default;
    ~World() {
        delete kernel;
    }


};


#endif //HYPERFACTORY_WORLD_H