cmake_minimum_required(VERSION 4.0)
project(CORDS_Engine)

set(CMAKE_CXX_STANDARD 23)

add_executable(CORDS_Engine
        main.cpp
        World.cpp
        WorldBlock.cpp
        WorldChunk.cpp
        WorldChunkCluster.cpp
        CustomMutex.cpp
        Coords.cpp
        Blocks/StaticBlock.cpp
        Serializer/SerialReader.cpp
        Serializer/SerialWriter.cpp
        Scheduler/SchedulerKernel.cpp
        Scheduler/SchedulerTask.cpp
        Scheduler/SchedulerWorker.cpp
        Scheduler/TaskQueue.cpp
        Debug/DebugTimer.cpp
        Debug/DebugTimer.h
        Serializer/SerialFileReader.cpp
        Serializer/SerialFileReader.h
        Serializer/SerialFileWriter.cpp
        Serializer/SerialFileWriter.h
        Blocks/TestingBlocks.cpp
        Blocks/TestingBlocks.h
        random/FastPRNG.cpp
        random/FastPRNG.h
)
