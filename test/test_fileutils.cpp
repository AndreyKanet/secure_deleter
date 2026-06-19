#include <gtest/gtest.h>
#include <fstream>
#include <vector>
#include <random>
#include "utils/FileUtils.h"

TEST(FileUtilsTest, FillBufferZero) {
    std::vector<char> buffer(100, 0xAA);
    std::mt19937 rng(12345);
    FileUtils::fillBuffer(buffer.data(), buffer.size(), OverwritePattern::ZERO, rng);
    for (char c : buffer) {
        EXPECT_EQ(c, 0x00);
    }
}

TEST(FileUtilsTest, FillBufferOne) {
    std::vector<char> buffer(100, 0x00);
    std::mt19937 rng(12345);
    FileUtils::fillBuffer(buffer.data(), buffer.size(), OverwritePattern::ONE, rng);
    for (char c : buffer) {
        EXPECT_EQ(c, static_cast<char>(0xFF));
    }
}

TEST(FileUtilsTest, FillBufferRandom) {
    std::vector<char> buffer(100);
    std::mt19937 rng1(12345);
    std::mt19937 rng2(12345);
    FileUtils::fillBuffer(buffer.data(), buffer.size(), OverwritePattern::RANDOM, rng1);
    std::vector<char> expected(100);
    FileUtils::fillBuffer(expected.data(), expected.size(), OverwritePattern::RANDOM, rng2);
    EXPECT_EQ(buffer, expected);
}