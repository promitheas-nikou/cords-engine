//
// Created by promitheas on 05/11/2025.
//

#ifndef CORDS_ENGINE_SERIALFILEWRITER_H
#define CORDS_ENGINE_SERIALFILEWRITER_H
#include "SerialWriter.h"


class SerialFileWriter:
    public SerialWriter
{
private:
    FILE* f;
    explicit SerialFileWriter(FILE* f): f{f} {}
public:
    void process_buffer() final;
    static SerialFileWriter* open_file(const char* filename);
    static void close_writer(SerialFileWriter* writer);
};


#endif //CORDS_ENGINE_SERIALFILEWRITER_H