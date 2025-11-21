//
// Created by promitheas on 17/10/2025.
//

#include "WorldBlock.h"
#include <iostream>
#include "Blocks/StaticBlock.h"
#include "Blocks/TestingBlocks.h"
#include "Scheduler/SchedulerWorker.h"

bool WorldBlock::PrepareTick(SchedulerWorker *worker) const {
    //;worker->TickRequireChunk(chunk)
    return true;
}

void WorldBlock::RandomTick() {
}

WorldBlock * WorldBlock::Deserialize(SerialReader *reader, const Coords& coords) {
    const BlockID id = reader->read_uint32();
    return WorldBlockFactory::Generate(id, coords);
}

void WorldBlock::Tick(SchedulerWorker *worker)  {
    return;
}

void WorldBlockFactory::Initialize() {
    singletons.emplace(0, nullptr);
    singletons.emplace(GrassBlock::ID, new GrassBlock());
    // singletons.emplace(TestingBlock::ID, new TestingBlock());
}

WorldBlock * WorldBlockFactory::Generate(const BlockID id, const Coords& coords) {
    auto iter = singletons.find(id);
    if (iter == singletons.end()) {
        switch (id) {
            case TestingBlock::ID:
                return new TestingBlock();
            default:
                return nullptr;
        }
    }
    return iter->second;
}
