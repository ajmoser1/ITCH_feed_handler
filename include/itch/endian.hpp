#pragma once
#include <cstdint>
#include <cstddef>

inline uint16_t load_be16(const std::byte* data) {
    return static_cast<uint16_t>(data[0]) << 8 | static_cast<uint16_t>(data[1]);
}
inline uint32_t load_be32(const std::byte* data) {
    return static_cast<uint32_t>(data[0]) << 24 | static_cast<uint32_t>(data[1]) << 16
         | static_cast<uint32_t>(data[2]) << 8  | static_cast<uint32_t>(data[3]);
}
inline uint64_t load_be48(const std::byte* data) {
return static_cast<uint64_t>(data[0]) << 40 | static_cast<uint64_t>(data[1]) << 32
     | static_cast<uint64_t>(data[2]) << 24 | static_cast<uint64_t>(data[3]) << 16
     | static_cast<uint64_t>(data[4]) << 8  | static_cast<uint64_t>(data[5]);
}
inline uint64_t load_be64(const std::byte* data) {
return static_cast<uint64_t>(data[0]) << 56 | static_cast<uint64_t>(data[1]) << 48
     | static_cast<uint64_t>(data[2]) << 40 | static_cast<uint64_t>(data[3]) << 32
     | static_cast<uint64_t>(data[4]) << 24 | static_cast<uint64_t>(data[5]) << 16
     | static_cast<uint64_t>(data[6]) << 8  | static_cast<uint64_t>(data[7]);
}