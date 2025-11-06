//
// Created by promitheas on 05/11/2025.
//

#include "SerialFileReader.h"

void SerialFileReader::refill_buffer() {
    const size_t delta = buffer_size - head;
    const size_t read = fread(&buffer[head], sizeof(char), delta, f);
    head += read;
}

SerialFileReader * SerialFileReader::open_file(const char *filename) {
    if (FILE* f = fopen(filename, "rb"); f)
        return new SerialFileReader(f);
    return nullptr;
}

void SerialFileReader::close_reader(SerialFileReader *reader) {
    if (reader) {
        fclose(reader->f);
        delete reader;
    }
}
