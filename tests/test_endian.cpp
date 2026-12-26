#include <gtest/gtest.h>
#include <array>
#include "itch/endian.hpp"

TEST(EndianTest, LoadBe16Zero) {
    std::array<std::byte, 2> stn = {std::byte{0x00}, std::byte{0x00}};
    EXPECT_EQ(load_be16(stn.data()), 0x0000);
}
TEST(EndianTest, LoadBe16Mixed) {
    std::array<std::byte, 2> stn = {std::byte{0x12}, std::byte{0x34}};
    EXPECT_EQ(load_be16(stn.data()), 0x1234);
}
TEST(EndianTest, LoadBe16Max) {
    std::array<std::byte, 2> stn = {std::byte{0xFF}, std::byte{0xFF}};
    EXPECT_EQ(load_be16(stn.data()), 0xFFFF);
}



TEST(EndianTest, LoadBe32Zero) {
    std::array<std::byte, 4> stn = {std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}};
    EXPECT_EQ(load_be32(stn.data()), 0x00000000);
}
TEST(EndianTest, LoadBe32Mixed) {
    std::array<std::byte, 4> stn = {std::byte{0x12}, std::byte{0x34}, std::byte{0x56}, std::byte{0x78}};
    EXPECT_EQ(load_be32(stn.data()), 0x12345678);
}
TEST(EndianTest, LoadBe32Max) {
    std::array<std::byte, 4> stn = {std::byte{0xFF}, std::byte{0xFF}, std::byte{0xFF}, std::byte{0xFF}};
    EXPECT_EQ(load_be32(stn.data()), 0xFFFFFFFF);
}



TEST(EndianTest, LoadBe48Zero) {
    std::array<std::byte, 6> stn = {std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}};
    EXPECT_EQ(load_be48(stn.data()), 0x000000000000);
}
TEST(EndianTest, LoadBe48Mixed) {
    std::array<std::byte, 6> stn = {std::byte{0x12}, std::byte{0x34}, std::byte{0x56}, std::byte{0x78}, std::byte{0x9A}, std::byte{0xBC}};
    EXPECT_EQ(load_be48(stn.data()), 0x123456789ABC);
}
TEST(EndianTest, LoadBe48Max) {
    std::array<std::byte, 6> stn = {std::byte{0xFF}, std::byte{0xFF}, std::byte{0xFF}, std::byte{0xFF}, std::byte{0xFF}, std::byte{0xFF}};
    EXPECT_EQ(load_be48(stn.data()), 0xFFFFFFFFFFFF);
}



TEST(EndianTest, LoadBe64Zero) {
    std::array<std::byte, 8> stn = {std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}};
    EXPECT_EQ(load_be64(stn.data()), 0x000000000000);
}
TEST(EndianTest, LoadBe64Mixed) {
    std::array<std::byte, 8> stn = {std::byte{0x12}, std::byte{0x34}, std::byte{0x56}, std::byte{0x78}, std::byte{0x9A}, std::byte{0xBC}, std::byte{0xDE}, std::byte{0xF0}};
    EXPECT_EQ(load_be64(stn.data()), 0x123456789ABCDEF0);
}
TEST(EndianTest, LoadBe64Max) {
    std::array<std::byte, 8> stn = {std::byte{0xFF}, std::byte{0xFF}, std::byte{0xFF}, std::byte{0xFF}, std::byte{0xFF}, std::byte{0xFF}, std::byte{0xFF}, std::byte{0xFF}};
    EXPECT_EQ(load_be64(stn.data()), 0xFFFFFFFFFFFFFFFF);
}