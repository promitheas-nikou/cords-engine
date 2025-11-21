//
// Created by promitheas on 17/10/2025.
//

#ifndef CORDS_ENGINE_WORLDTILE_H
#define CORDS_ENGINE_WORLDTILE_H
#include <iosfwd>

#include "Coords.h"
#include <set>
#include <unordered_map>

#include "Serializer/SerialReader.h"
#include "Serializer/SerialWriter.h"

class SchedulerWorker;

/**
 * A block in the world
 */
class WorldBlock {
protected:
public:
    bool does_tick = false;
    typedef uint32_t BlockID;

    const BlockID id;

    /**
     * This is called before tick to ensure that tick will execute WITHOUT ERRORS
     * AND WITHOUT WAITING ON ***ANY*** locks
     * @param worker The worker handling the call
     * @return true if it succeded in acquiring all the necessary locks, false otherwise
     */
    virtual bool PrepareTick(SchedulerWorker* worker) const;

    virtual void Serialize(SerialWriter* writer) const {
        writer->write_uint32(id);
    }

    virtual void RandomTick();

    static WorldBlock* Deserialize(SerialReader* reader, const Coords& coords);

    virtual void Tick(SchedulerWorker* worker);
    explicit WorldBlock(const BlockID id) : id(id) {}
    virtual ~WorldBlock() = default;

};

namespace WorldBlockFactory {
    typedef WorldBlock::BlockID BlockID;

    /**
     * Set of ids that represent stateless blocks, that can be represented as singletons.
     */
    inline std::unordered_map<BlockID, WorldBlock*> singletons;
    void Initialize();
    WorldBlock* Generate(BlockID id, const Coords& coords);

};

#endif //CORDS_ENGINE_WORLDTILE_H