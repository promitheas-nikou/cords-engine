#include <cstdio>
#include <iostream>
#include "World.h"
#include "WorldBlock.h"
#include "WorldChunk.h"
#include "Serializer/SerialFileWriter.h"


void benchmark(size_t workers, size_t x, size_t y, size_t z, size_t ticks) {
    World* world = new World();
    //printf("Starting simulation...\nGenerating...\n");
    size_t startx = 0;
    size_t starty = 0;
    size_t startz = 0;
    int d,w;
    //scanf("%d %d",&d,&w);
    size_t endx = x;
    size_t endy = y;
    size_t endz = z;
    WorldBlockFactory::Initialize();

    timespec start, end;

    clock_gettime(CLOCK_MONOTONIC, &start);
    world->InitializeKernel(workers);
    clock_gettime(CLOCK_MONOTONIC, &end);
    double diff = static_cast<double>(end.tv_sec - start.tv_sec);
    diff += (end.tv_nsec - start.tv_nsec)/1000000000.;
    printf("%lf\n", diff);

    clock_gettime(CLOCK_MONOTONIC, &start);
    world->Generate(startx>>4,starty>>4,startz>>4,
        endx>>4,endy>>4,endz>>4);
    clock_gettime(CLOCK_MONOTONIC, &end);
    diff = static_cast<double>(end.tv_sec - start.tv_sec);
    diff += (end.tv_nsec - start.tv_nsec)/1000000000.;
    printf("%lf\n", diff);

    //SerialWriter *writer = SerialFileWriter::open_file("test.cnk");
    //world->chunks[Coords(0,0,0)]->Serialize(writer);
    //SerialFileWriter::close_writer(static_cast<SerialFileWriter *>(writer));
    // std::cout << world->chunks.size();
    for (int i=0;i<ticks;i++) {
        clock_gettime(CLOCK_MONOTONIC, &start);
        world->TickWorld();
        clock_gettime(CLOCK_MONOTONIC, &end);
        diff = static_cast<double>(end.tv_sec - start.tv_sec);
        diff += (end.tv_nsec - start.tv_nsec)/1000000000.;
        printf("%lf\n", diff);
    }
    //printf("Completed simulation of %lu ticks with %llu blocks\n", ticks, world->chunks.size()*WorldChunk::total_size);

}

int main(int argc, char* argv[]) {
    if (argc!=6) {
        printf("Usage: cords w x y z t\n");
        return -1;
    }
    size_t w, x, y, z, t;
    sscanf(argv[1], "%lu", &w);
    sscanf(argv[2], "%lu", &x);
    sscanf(argv[3], "%lu", &y);
    sscanf(argv[4], "%lu", &z);
    sscanf(argv[5], "%lu", &t);
    benchmark(w,x,y,z,t);
}
