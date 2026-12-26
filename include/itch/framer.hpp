#include "itch/endian.hpp"
#include <span>

//iterate a std::span<const std::byte> message by message using the 2-byte length prefix. 
//Yield each message’s bytes (type byte first).
//Stop cleanly at an incomplete final message and report how many bytes were left over



std::span<const std::byte>