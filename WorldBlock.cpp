//
// Created by promitheas on 17/10/2025.
//

#include "WorldBlock.h"
#include <iostream>
#include "Blocks/StaticBlock.h"
#include "Scheduler/SchedulerWorker.h"

bool WorldBlock::PrepareTick(SchedulerWorker *worker) const {
    //;worker->TickRequireChunk(chunk)
    return true;
}

WorldBlock * WorldBlock::Deserialize(const SerialReader *reader, const Coords& coords) {
    const BlockID id = reader->read_uint32();
    return WorldBlockFactory::Generate(id, coords);
}

void WorldBlock::Tick(SchedulerWorker *worker)  {
    return;
}

void WorldBlockFactory::Initialize() {
    singletons.emplace(0, nullptr);
    singletons.emplace(1, new GrassBlock());
}

WorldBlock * WorldBlockFactory::Generate(const BlockID id, const Coords& coords) {
    auto iter = singletons.find(id);
    if (iter == singletons.end()) {
        return nullptr;
    }
    return iter->second;
}
