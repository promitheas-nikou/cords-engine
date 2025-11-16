//
// Created by promitheas on 18/10/2025.
//

#ifndef CORDS_ENGINE_WORLD_H
#define CORDS_ENGINE_WORLD_H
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
    pthread_mutex_t chunk_gen_lock;
    std::unordered_map<ChunkId,WorldChunk*,Coords::Hash> chunks;
    std::unordered_map<ChunkId,WorldChunkCluster*,Coords::Hash> chunk_clusters;

    SchedulerKernel* kernel;

    void SortChunkToCluster(ChunkId w, WorldChunk* chunk);
    void PutNewChunk(ChunkId id, WorldChunk* chunk);

    void TickWorld();
    void InitializeKernel(size_t workers);
    void Generate(int64_t startx, int64_t starty, int64_t startz, int64_t endx, int64_t endy, int64_t endz);
    World();
    ~World() {
        delete kernel;
    }


};


#endif //CORDS_ENGINE_WORLD_H