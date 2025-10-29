//
// Created by promitheas on 25/10/2025.
//

#ifndef HYPERFACTORY_SCHEDULERTASK_H
#define HYPERFACTORY_SCHEDULERTASK_H
#include <cstdint>

#include "../WorldChunkCluster.h"


struct SchedulerTask {
    enum TaskType: uint8_t {
        DO_NOTHING = 0,
        CLUSTER_TICK = 1,
        CHUNK_GEN = 2,
        NO_MORE_TASKS = 255
    };
public:
    TaskType type = DO_NOTHING;
    struct ClusterTick {
        WorldChunkCluster* cluster;
        ClusterTick(WorldChunkCluster* cluster): cluster{cluster} {}
        ClusterTick() = default;
        ~ClusterTick() = default;
    };
    struct ChunkGen {
        Coords chunk_coords;
        ChunkGen(const Coords &chunk_coords): chunk_coords(chunk_coords) {}
        ChunkGen() = default;
        ~ChunkGen() = default;
    };
    union Payload {
        ClusterTick tick;
        ChunkGen gen;
        Payload() = default;
        ~Payload() = default;
    };
    Payload payload;

    SchedulerTask() = default;
    SchedulerTask(const TaskType type, const Payload &payload): type{type}, payload{payload} {}
    ~SchedulerTask() {
        switch (type) {
            case CLUSTER_TICK:
                payload.tick.~ClusterTick();
                break;
            case CHUNK_GEN:
                payload.gen.~ChunkGen();
                break;
            default:
                break;
        }
    }
    static SchedulerTask make_cluster_tick(WorldChunkCluster* cluster) {
        SchedulerTask task;
        task.type = CLUSTER_TICK;
        task.payload.tick.cluster = cluster;
        return task;
    }

    static SchedulerTask make_chunk_gen(const Coords& coords) {
        SchedulerTask task;
        task.type = CHUNK_GEN;
        task.payload.gen.chunk_coords = coords;
        return task;
    }

    static SchedulerTask make_no_more_tasks() {
        SchedulerTask task;
        task.type = NO_MORE_TASKS;
        // ReSharper disable once CppSomeObjectMembersMightNotBeInitialized
        return task;
    }
};


#endif //HYPERFACTORY_SCHEDULERTASK_H