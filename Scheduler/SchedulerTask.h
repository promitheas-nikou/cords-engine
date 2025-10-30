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
    struct NothingPayload {
        constexpr NothingPayload() = default;
        constexpr ~NothingPayload() = default;
    };
    union Payload {
        ClusterTick tick;
        ChunkGen gen;
        NothingPayload nothing;
        constexpr Payload() = default;
        constexpr Payload(NothingPayload p): nothing{p} {} // NOLINT(*-explicit-constructor)
        constexpr Payload(ClusterTick p): tick{p} {} // NOLINT(*-explicit-constructor)
        constexpr Payload(ChunkGen p): gen{p} {} // NOLINT(*-explicit-constructor)
        constexpr ~Payload() = default;
    };
    Payload payload;

    constexpr SchedulerTask(): payload() {}

    constexpr SchedulerTask(const TaskType type, const Payload &payload): type{type}, payload{payload} {}
    constexpr ~SchedulerTask() {
        switch (type) {
            case CLUSTER_TICK:
                payload.tick.~ClusterTick();
                break;
            case CHUNK_GEN:
                payload.gen.~ChunkGen();
                break;
            case NO_MORE_TASKS:
                break;
            default:
                break;
        }
    }
    static constexpr SchedulerTask make_cluster_tick(WorldChunkCluster* cluster) {
        return {CLUSTER_TICK, ClusterTick(cluster)};
    }

    static constexpr SchedulerTask make_chunk_gen(const Coords& coords) {
        return {CLUSTER_TICK, ChunkGen(coords)};
    }

    static constexpr SchedulerTask make_no_more_tasks() {
        return {NO_MORE_TASKS, NothingPayload()};
    }
};



#endif //HYPERFACTORY_SCHEDULERTASK_H