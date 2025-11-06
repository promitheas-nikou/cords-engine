#include <cstdio>
#include <iostream>
#include "World.h"
#include "WorldBlock.h"
#include "WorldChunk.h"
#include "Serializer/SerialFileWriter.h"

int main(int argc, char** argv) {
    World* world = new World();
    printf("Starting simulation...\nGenerating...\n");
    size_t startx = 0;
    size_t starty = 0;
    size_t startz = 0;
    int d,w;
    //scanf("%d %d",&d,&w);
    size_t endx = 1<<10;
    size_t endy = 1<<10;
    size_t endz = 1<<10;
    WorldBlockFactory::Initialize();

    world->InitializeKernel(1);
    world->Generate(w,startx>>4,starty>>4,startz>>4,
        endx>>4,endy>>4,endz>>4);
    SerialWriter *writer = SerialFileWriter::open_file("test.cnk");
    world->chunks[Coords(0,0,0)]->Serialize(writer);
    SerialFileWriter::close_writer(static_cast<SerialFileWriter *>(writer));
    std::cout << world->chunks.size();
    for (int i=0;i<1000;i++)
        world->TickWorld();
    printf("Completed simulation of 1000 ticks with %llu blocks\n",world->chunks.size()*WorldChunk::total_size);
}
