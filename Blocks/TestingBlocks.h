//
// Created by promitheas on 20/11/2025.
//

#ifndef CORDS_ENGINE_TESTINGBLOCKS_H
#define CORDS_ENGINE_TESTINGBLOCKS_H
#include "../WorldBlock.h"


class TestingBlock final : public WorldBlock {
public:
    static constexpr uint32_t ID = 1<<24;
    uint8_t state = 0;
    bool PrepareTick(SchedulerWorker *worker) const override;

    void Serialize(SerialWriter *writer) const override;

    void Tick(SchedulerWorker *worker) override;
    TestingBlock(): WorldBlock(ID) {
        does_tick = true;
    }
    ~TestingBlock() override = default;
};


#endif //CORDS_ENGINE_TESTINGBLOCKS_H