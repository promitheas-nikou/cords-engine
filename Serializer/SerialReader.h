//
// Created by promitheas on 24/10/2025.
//

#ifndef CORDS_ENGINE_SERIALREADER_H
#define CORDS_ENGINE_SERIALREADER_H
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <memory>
#include <bit>
#include <cstring>
#include <fstream>


class SerialReader {
public:
    static constexpr size_t buffer_size = 1<<16;
    static constexpr size_t min_space = 128;
protected:
    char buffer[buffer_size];
    /**
     * The head, the last actual data in the buffer
     */
    size_t head = 0;
    /**
     * The tail, where data is read
     */
    size_t tail = 0;
public:
    /**
     * Refills the buffer with new data, AFTER HEAD
     */
    virtual void refill_buffer() = 0;
    void check_buffer() {
        if (head-tail < min_space) {
            memmove(buffer, buffer+tail, head-tail);
            head = head-tail;
            tail = head;
            refill_buffer();
        }
    }

    size_t read_bytes(char* data, size_t max_size) {
        size_t remaining = max_size;
        while (true) {
            if (remaining <= head-tail) {
                //if less than current buffer
                memcpy(data, buffer+tail, remaining);
                tail += remaining;
                remaining = 0;
                check_buffer();
                break;
            }
            size_t delta = head-tail;
            memcpy(data, buffer+tail, delta);
            remaining -= delta;
            data += delta;
            head = tail = 0;
            refill_buffer();
            if (head==0)//no more data
                break;
        }
        return max_size - remaining;
    }

    template<std::signed_integral I>
    [[nodiscard]] I read_int() {
        check_buffer();
        I result;
        memcpy(&result, buffer+tail, sizeof(I));
        tail += sizeof(I);
        if constexpr (std::endian::native==std::endian::big) {
            result = std::byteswap(result);
        }
        return result;
    }

    template<std::unsigned_integral I>
    [[nodiscard]] I read_uint() {
        check_buffer();
        I result;
        memcpy(&result, buffer+tail, sizeof(I));
        tail += sizeof(I);
        if constexpr (std::endian::native==std::endian::big) {
            result = std::byteswap(result);
        }
        return result;
    }

    [[nodiscard]] int8_t read_int8() {return read_int<int8_t>();}
    [[nodiscard]] int16_t read_int16() {return read_int<int16_t>();}
    [[nodiscard]] int32_t read_int32() {return read_int<int32_t>();}
    [[nodiscard]] int64_t read_int64() {return read_int<int64_t>();}
    [[nodiscard]] uint8_t read_uint8() {return read_uint<uint8_t>();}
    [[nodiscard]] uint16_t read_uint16() {return read_uint<uint16_t>();}
    [[nodiscard]] uint32_t read_uint32() {return read_uint<uint32_t>();}
    [[nodiscard]] uint64_t read_uint64() {return read_uint<uint64_t>();}

    SerialReader() = default;
};


#endif //CORDS_ENGINE_SERIALREADER_H