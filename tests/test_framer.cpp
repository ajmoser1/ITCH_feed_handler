#include <gtest/gtest.h>
#include <cstddef>
#include <span>
#include <array>
#include <vector>
#include "itch/framer.hpp"

TEST(FramerTest, EmptyBuffer) {
    std::size_t calls = 0;
    std::size_t leftover = frame({}, [&](std::span<const std::byte>) { ++calls; });
    EXPECT_EQ(calls, 0u);
    EXPECT_EQ(leftover, 0u);
}



TEST(FramerTest, TwoMessagesReturned) {
    std::array<std::byte, 7> buf = {std::byte{0x00}, std::byte{0x02}, std::byte{0x41}, std::byte{0x42}, std::byte{0x00}, std::byte{0x01}, std::byte{0x43}};
    std::vector<std::span<const std::byte>> msgs;

    std::size_t leftover = frame(buf, [&](std::span<const std::byte> msg) {
        msgs.push_back(msg);
    });

    ASSERT_EQ(msgs.size(), 2u);
    EXPECT_EQ(msgs[0].size(), 2u);
    EXPECT_EQ(msgs[0][0], std::byte{0x41});
    EXPECT_EQ(msgs[0][1], std::byte{0x42});
    EXPECT_EQ(msgs[1].size(), 1u);
    EXPECT_EQ(msgs[1][0], std::byte{0x43});
    EXPECT_EQ(leftover, 0u);
}


TEST(FramerTest, EndsMidPrefix) {
    std::array<std::byte, 5> buf = {std::byte{0x00}, std::byte{0x02}, std::byte{0x41}, std::byte{0x42}, std::byte{0x00}};
    std::vector<std::span<const std::byte>> msgs;

    std::size_t leftover = frame(buf, [&](std::span<const std::byte> msg) {
        msgs.push_back(msg);
    });
    ASSERT_EQ(msgs.size(), 1u);
    EXPECT_EQ(msgs[0][0], std::byte{0x41});
    EXPECT_EQ(msgs[0][1], std::byte{0x42});
    EXPECT_EQ(leftover, 1u);
}

TEST(FramerTest, EndsMidMessage) {
    std::array<std::byte, 3> buf = {std::byte{0x00}, std::byte{0x02}, std::byte{0x41}};
    std::vector<std::span<const std::byte>> msgs;

    std::size_t leftover = frame(buf, [&](std::span<const std::byte> msg) {
        msgs.push_back(msg);
    });
    ASSERT_EQ(msgs.size(), 0u);
    EXPECT_EQ(leftover, 3u);
}