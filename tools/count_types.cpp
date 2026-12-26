#include <fstream>
#include <iostream>
#include <array>
#include <vector>
#include <cstddef>
#include <span>
#include "itch/framer.hpp"

//Checkpoint: run count_types on head_200mb.bin. The per-type counts sum to total. 
//Paste the table into LOG.md



int main(int argc, char* argv[]) {
    
    if (argc != 2){
        std::cerr << "Please include a filepath.\n";
        return 1;
    }
    std::array<std::size_t, 256> counts{};
    std::size_t total = 0;
    
    std::ifstream file(argv[1], std::ios::binary | std::ios::ate);

    if (!file) {
        std::cerr << "File couldn't be opened.\n";
        return 1;
    }
    
    std::vector<std::byte> buf(static_cast<std::size_t>(file.tellg()));
    file.seekg(0);
    file.read(reinterpret_cast<char*>(buf.data()),
          static_cast<std::streamsize>(buf.size()));
    
    if (!file) {
        std::cerr << "File couldn't be read.\n";
        return 1;
    }
    
    std::size_t leftover = frame(buf, [&](std::span<const std::byte> msg) {
        ++total;
        if (!msg.empty()) {
            ++counts[std::to_integer<std::size_t>(msg[0])];
        }
    });

    std::cout << "Total: " << total << "\n";
    std::cout << "Leftover: " << leftover << "\n";
    std::size_t sum = 0;
    for (std::size_t i = 0; i < counts.size(); ++i) {
        if (counts[i]) {
            std::cout << static_cast<char>(i) << " " << counts[i] << "\n";
            sum += counts[i];
        }
    }
    std::cout << "Sum of counts: " << sum << "\n";
    return 0;


}