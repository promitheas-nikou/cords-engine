//
// Created by promitheas on 18/10/2025.
//

#include "World.h"

#include <cstdio>
#include <unistd.h>

#include "WorldChunk.h"
#include "WorldChunkCluster.h"

#include <time.h>
struct timespec prev,cur;
float avetime = -1;
void printdiff(const char *str) {
    prev=cur;
    clock_gettime(CLOCK_MONOTONIC, &cur);

    const double diff = static_cast<double>(cur.tv_sec - prev.tv_sec) +
           static_cast<double>(cur.tv_nsec - prev.tv_nsec) / 1e9;
    if (avetime<0)
        avetime=diff;
    avetime = (diff+49*avetime)/50;
    printf("%s: %lf\n",str, diff);
}

void World::TickWorld() {
    clock_gettime(CLOCK_MONOTONIC, &cur);

    //scheduler.AwaitAll();
    kernel->ScheduleTick();
    kernel->AwaitAllWorkers();

    printdiff("ticktime");
}

void World::InitializeKernel(const size_t workers) {
    kernel = new SchedulerKernel(workers);
    kernel->world = this;
}

void World::Generate(const size_t workers, const int64_t startx, const int64_t starty, const int64_t startz, const int64_t endx, const int64_t endy, const int64_t endz) {
    for (int64_t z = startz; z < endz; z++) {
        for (int64_t y = starty; y < endy; y++) {
            for (int64_t x = startx; x < endx; x++) {
                ChunkId id = Coords(x, y, z);
                WorldChunk * chunk = new WorldChunk(id);
                // chunk->Generate();
                chunks.emplace(std::pair(id, chunk));
                //printf("%p -> %lld\n",chunk, id);
                SortChunkToCluster(x, y, z, chunk);
            }
        }
    }
}

void World::SortChunkToCluster(const int64_t x, const int64_t y, const int64_t z, WorldChunk * const chunk) {
    ChunkId clusterid = Coords(x>>3, y>>2, z>>3);
    if (chunk_clusters[clusterid]==nullptr) {
        //printf("clusterid = %lld (%lld, %lld, %lld)\n", clusterid, x>>2, y>>2, z>>2);
        chunk_clusters[clusterid] = new WorldChunkCluster();
    }
    chunk_clusters[clusterid]->chunks[WorldChunkCluster::ConvertCoords(Coords(x,y,z))] = chunk;
}
