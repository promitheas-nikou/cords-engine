//
// Created by promitheas on 23/10/2025.
//

#ifndef CORDS_ENGINE_STATICBLOCK_H
#define CORDS_ENGINE_STATICBLOCK_H
#include "../WorldBlock.h"


/**
 * A STATIC, UNCHANGING, STATELESS BLOCK.
 */
class StaticWorldBlock: public WorldBlock {
public:
    bool PrepareTick(SchedulerWorker* worker) const final {
        return true;
    }

    void Tick(SchedulerWorker* worker) final {
        return;
    }

    explicit StaticWorldBlock(const BlockID id) : WorldBlock(id) {
        does_tick = false;
    }
    ~StaticWorldBlock() override = default;
};

/** This is a StaticWorldBlock tile. Refrain from manually invoking constructor */
class GrassBlock final: public StaticWorldBlock {
public:
    static constexpr uint32_t ID = 1;
    GrassBlock(): StaticWorldBlock(ID) {}
    ~GrassBlock() override = default;

};

#endif //CORDS_ENGINE_STATICBLOCK_H