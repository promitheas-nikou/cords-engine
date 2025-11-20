//
// Created by promitheas on 20/11/2025.
//

#include "TestingBlocks.h"

bool TestingBlock::PrepareTick(SchedulerWorker *worker) const {
    // WorldBlock::PrepareTick(worker);
    return true;
}

void TestingBlock::Serialize(SerialWriter *writer) const {
    writer->write_uint32(ID|state);
}

void TestingBlock::Tick(SchedulerWorker *worker) {
    // WorldBlock::Tick(worker);
    // printf("Tick!\n");
    // state = rand() & 255;
    state = (state+1)&255;
    // if (state>17) {
    //     state *= 0x12759871;
    //     state ^= state<<5;
    //     state ^= state>>3;
    // }
}
