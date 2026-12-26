#pragma once
#include "itch/endian.hpp"
#include <span>
#include <cstddef>


//iterate a std::span<const std::byte> message by message using the 
//2-byte length prefix. 
//Yield each message’s bytes (type byte first).
//Stop cleanly at an incomplete final message and report how many bytes were left over



template <class F>
std::size_t frame(std::span<const std::byte> buf, F&& f) {
    
    std::size_t offset = 0;
    std::size_t length = 0;
    while (true){
        if (buf.size() - offset < 2) {
            break;
        }
        length = load_be16(buf.data() + offset);
        if (length > buf.size() - offset - 2) {
            break;
        }
        f(buf.subspan(offset + 2, length));

        offset = offset + length + 2;
    }
    return buf.size() - offset;
}