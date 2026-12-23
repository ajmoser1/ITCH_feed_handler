#include <fstream>
#include <iostream>
#include <array>
#include <vector>

int main(int argc, char* argv[]) {
    if (argc != 2){
        std::cerr << "Please include a filepath.\n";
        return 1;
    }
    std::ifstream file(argv[1], std::ios::binary);
    if (!file){
        std::cerr << "File couldn't be opened.\n";
        return 1;
    }

    std::array<char, 2> s;
    for (int i = 0; i < 20; ++i) {
        file.read(s.data(), s.size());
        if (!file) {break;}
        int length = static_cast<unsigned char>(s[0]) * 256 + static_cast<unsigned char>(s[1]);
        std::vector<char> v(length);
        file.read(v.data(), length);
        if (!file) {break;}
        std::cout << length << " " << v[0] << " ";
        std::cout <<"\n";
    }
    return 0;
}