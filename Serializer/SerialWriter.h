//
// Created by promitheas on 24/10/2025.
//

#ifndef HYPERFACTORY_SERIALWRITER_H
#define HYPERFACTORY_SERIALWRITER_H
#include <cstdint>
#include <iostream>
#include <memory>
#include <bit>
#include <fstream>


class SerialWriter {
private:
    std::unique_ptr<std::ostream> stream;
public:
    void write_bytes(const char* data, const size_t size) const {
        stream->write(data, size);
    }

    void write_uint8(const uint8_t data) const {
        stream->write(reinterpret_cast<const char*>(&data), sizeof(data));
    }

    void write_uint16(uint16_t data) const {
        if constexpr (std::endian::native==std::endian::big) {
            data = std::byteswap(data);
        }
        stream->write(reinterpret_cast<const char*>(&data), sizeof(data));
    }

    void write_uint32(uint32_t data) const {
        if constexpr (std::endian::native==std::endian::big) {
            data = std::byteswap(data);
        }
        stream->write(reinterpret_cast<const char*>(&data), sizeof(data));
    }

    void write_uint64(uint64_t data) const {
        if constexpr (std::endian::native==std::endian::big) {
            data = std::byteswap(data);
        }
        stream->write(reinterpret_cast<const char*>(&data), sizeof(data));
    }


    void write_int8(const uint8_t data) const {
        stream->write(reinterpret_cast<const char*>(&data), sizeof(data));
    }

    void write_int16(uint16_t data) const {
        if constexpr (std::endian::native==std::endian::big) {
            data = std::byteswap(data);
        }
        stream->write(reinterpret_cast<const char*>(&data), sizeof(data));
    }

    void write_int32(uint32_t data) const {
        if constexpr (std::endian::native==std::endian::big) {
            data = std::byteswap(data);
        }
        stream->write(reinterpret_cast<const char*>(&data), sizeof(data));
    }

    void write_int64(uint64_t data) const {
        if constexpr (std::endian::native==std::endian::big) {
            data = std::byteswap(data);
        }
        stream->write(reinterpret_cast<const char*>(&data), sizeof(data));
    }

    void flush() const {
        stream->flush();
    }

    /**
     *
     * @param stream_uptr Unique pointer to a stream that will be moved
     */
    explicit SerialWriter(std::unique_ptr<std::ostream> stream_uptr): stream(std::move(stream_uptr)) {}
    static SerialWriter open_file(const char* filename) {
        return SerialWriter(std::make_unique<std::ofstream>(std::ofstream(filename)));
    }
};


#endif //HYPERFACTORY_SERIALWRITER_H
