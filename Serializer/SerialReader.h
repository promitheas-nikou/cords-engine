//
// Created by promitheas on 24/10/2025.
//

#ifndef CORDS_ENGINE_SERIALREADER_H
#define CORDS_ENGINE_SERIALREADER_H
#include <cstdint>
#include <iostream>
#include <memory>
#include <bit>
#include <fstream>


class SerialReader {
private:
    std::unique_ptr<std::istream> stream;
public:
    size_t read_bytes(char* data, size_t max_size) const {
        stream->read(data, max_size);
        return stream->gcount();
    }

    [[nodiscard]] uint8_t read_uint8() const {
        uint8_t data;
        stream->read(reinterpret_cast<char *>(&data), sizeof(data));
        return data;
    }

    [[nodiscard]] uint16_t read_uint16() const {
        uint16_t data;
        stream->read(reinterpret_cast<char *>(&data), sizeof(data));
        if constexpr (std::endian::native==std::endian::big) {
            data = std::byteswap(data);
        }
        return data;
    }

    [[nodiscard]] uint32_t read_uint32() const {
        uint32_t data;
        stream->read(reinterpret_cast<char *>(&data), sizeof(data));
        if constexpr (std::endian::native==std::endian::big) {
            data = std::byteswap(data);
        }
        return data;
    }

    [[nodiscard]] uint64_t read_uint64() const {
        uint64_t data;
        stream->read(reinterpret_cast<char *>(&data), sizeof(data));
        if constexpr (std::endian::native==std::endian::big) {
            data = std::byteswap(data);
        }
        return data;
    }

    [[nodiscard]] int8_t read_int8() const {
        int8_t data;
        stream->read(reinterpret_cast<char *>(&data), sizeof(data));
        return data;
    }

    [[nodiscard]] int16_t read_int16() const {
        int16_t data;
        stream->read(reinterpret_cast<char *>(&data), sizeof(data));
        if constexpr (std::endian::native==std::endian::big) {
            data = std::byteswap(data);
        }
        return data;
    }

    [[nodiscard]] int32_t read_int32() const {
        int32_t data;
        stream->read(reinterpret_cast<char *>(&data), sizeof(data));
        if constexpr (std::endian::native==std::endian::big) {
            data = std::byteswap(data);
        }
        return data;
    }

    [[nodiscard]] int64_t read_int64() const {
        int64_t data;
        stream->read(reinterpret_cast<char *>(&data), sizeof(data));
        if constexpr (std::endian::native==std::endian::big) {
            data = std::byteswap(data);
        }
        return data;
    }

    /**
     *
     * @param stream_uptr Unique pointer to a stream that will be moved
     */
    explicit SerialReader(std::unique_ptr<std::istream> stream_uptr): stream(std::move(stream_uptr)) {}
    static SerialReader open_file(const char* filename) {
        return SerialReader(std::make_unique<std::ifstream>(std::ifstream(filename)));
    }
};


#endif //CORDS_ENGINE_SERIALREADER_H