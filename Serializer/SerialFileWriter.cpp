//
// Created by promitheas on 05/11/2025.
//

#include "SerialFileWriter.h"

void SerialFileWriter::process_buffer() {
    size_t written = 0;
    while (true) {
        written += fwrite(&buffer[written], sizeof(char), head, f);
        if (written == head)
            break;
        printf("ERROR WRITING FILE!!!!\n");
    }
    head = 0;
}

SerialFileWriter * SerialFileWriter::open_file(const char *filename) {
    FILE* f = fopen(filename, "wb");
    if (f)
        return new SerialFileWriter(f);
    return nullptr;
}

void SerialFileWriter::close_writer(SerialFileWriter *writer) {
    if (writer) {
        writer->process_buffer();
        fclose(writer->f);
        delete writer;
    }
}
