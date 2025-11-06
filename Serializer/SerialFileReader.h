//
// Created by promitheas on 05/11/2025.
//

#ifndef CORDS_ENGINE_SERIALFILEREADER_H
#define CORDS_ENGINE_SERIALFILEREADER_H
#include "SerialReader.h"


class SerialFileReader:
    public SerialReader
{
private:
    FILE* f;
    explicit SerialFileReader(FILE* f): f{f} {};
public:
    void refill_buffer() final;
    static SerialFileReader* open_file(const char* filename);
    static void close_reader(SerialFileReader* reader);
};


#endif //CORDS_ENGINE_SERIALFILEREADER_H