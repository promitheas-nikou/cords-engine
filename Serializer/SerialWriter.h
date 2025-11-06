//
// Created by promitheas on 24/10/2025.
//

#ifndef CORDS_ENGINE_SERIALWRITER_H
#define CORDS_ENGINE_SERIALWRITER_H
#include <cstdint>
#include <iostream>
#include <memory>
#include <bit>
#include <cstring>
#include <fstream>


class SerialWriter {
protected:
    constexpr static size_t buffer_size = 1<<16;
    constexpr static size_t min_space = 128;
    char buffer[buffer_size];
    size_t head = 0;
public:
    /**
     * Processes data from buffer and moves head BACK TO ZERO
     */
    virtual void process_buffer() = 0;
    void check_buffer() {
        if (head >= buffer_size - min_space) {
            process_buffer();
        }
    }
    template<std::signed_integral I>
    void write_int(I i) {
        check_buffer();
        if constexpr (std::endian::native==std::endian::big)
            i = std::byteswap(i);
        memcpy(buffer + head, &i, sizeof(i));
        head += sizeof(i);
    }
    template<std::unsigned_integral I>
    void write_uint(I i) {
        check_buffer();
        if constexpr (std::endian::native==std::endian::big)
            i = std::byteswap(i);
        memcpy(buffer + head, &i, sizeof(i));
        head += sizeof(i);
    }

    void write_int8(int8_t i) {write_int<int8_t>(i);}
    void write_int16(int16_t i) {write_int<int16_t>(i);}
    void write_int32(int32_t i) {write_int<int32_t>(i);}
    void write_int64(int64_t i) {write_int<int64_t>(i);}
    void write_uint8(uint8_t i) {write_uint<uint8_t>(i);}
    void write_uint16(uint16_t i) {write_uint<uint16_t>(i);}
    void write_uint32(uint32_t i) {write_uint<uint32_t>(i);}
    void write_uint64(uint64_t i) {write_uint<uint64_t>(i);}

    SerialWriter() = default;
};


#endif //CORDS_ENGINE_SERIALWRITER_H
