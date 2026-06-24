#include <gtest/gtest.h>
#include <filesystem>
#include <fstream>
#include <cstring>
#include "core/SecureDeleter.h"
#include "utils/FileUtils.h"

namespace fs = std::filesystem;

class SecureDeleterTest : public ::testing::Test {
protected:
    void SetUp() override {
        test_dir_ = fs::temp_directory_path() / "secure_deleter_test";
        fs::create_directory(test_dir_);
        test_file_ = test_dir_ / "test.dat";

        std::ofstream ofs(test_file_, std::ios::binary);
        const size_t size = 1024 * 1024;
        std::vector<char> data(size, 0xAA);
        ofs.write(data.data(), size);
        ofs.close();
    }

    void TearDown() override {
        fs::remove_all(test_dir_);
    }

    fs::path test_dir_;
    fs::path test_file_;
};

TEST_F(SecureDeleterTest, OverwriteZeroSinglePass) {
    SecureDeleter deleter;
    EXPECT_TRUE(deleter.overwrite(test_file_.string(), OverwritePattern::ZERO, 1));


    std::ifstream ifs(test_file_, std::ios::binary);
    char byte;
    std::streamsize totalRead = 0;
    while (ifs.get(byte)) {
        EXPECT_EQ(byte, 0x00);
        ++totalRead;
    }
    EXPECT_GT(totalRead, 0);
}

TEST_F(SecureDeleterTest, OverwriteFFMultiPass) {
    SecureDeleter deleter;
    EXPECT_TRUE(deleter.overwrite(test_file_.string(), OverwritePattern::ONE, 3));

    std::ifstream ifs(test_file_, std::ios::binary);
    char byte;
    while (ifs.get(byte)) {
        EXPECT_EQ(byte, static_cast<char>(0xFF));
    }
}

TEST_F(SecureDeleterTest, VerifySuccess) {
    SecureDeleter deleter;
    deleter.overwrite(test_file_.string(), OverwritePattern::RANDOM, 1);
    EXPECT_TRUE(deleter.verify(test_file_.string(), OverwritePattern::RANDOM));
}

TEST_F(SecureDeleterTest, VerifyFailsOnWrongPattern) {
    SecureDeleter deleter;
    deleter.overwrite(test_file_.string(), OverwritePattern::ZERO, 1);
    EXPECT_FALSE(deleter.verify(test_file_.string(), OverwritePattern::RANDOM));
}

TEST_F(SecureDeleterTest, DeleteSecurelyRemovesFile) {
    SecureDeleter deleter;
    auto result = deleter.deleteSecurely(test_file_.string(), OverwritePattern::ZERO, 1);
    EXPECT_TRUE(result.success);
    EXPECT_FALSE(fs::exists(test_file_));
}

TEST_F(SecureDeleterTest, DeleteSecurelyLogsErrorIfFileNotExists) {
    SecureDeleter deleter;
    fs::remove(test_file_);
    auto result = deleter.deleteSecurely(test_file_.string(), OverwritePattern::ZERO, 1);
    EXPECT_FALSE(result.success);
    EXPECT_EQ(result.status, OperationStatus::ERR);
}

TEST_F(SecureDeleterTest, OverwriteThrowsIfFileNotExists) {
    SecureDeleter deleter;
    fs::remove(test_file_);
    EXPECT_THROW(
        deleter.overwrite(test_file_.string(), OverwritePattern::ZERO, 1),
        std::runtime_error
    );
}

TEST_F(SecureDeleterTest, VerifyThrowsIfFileNotExists) {
    SecureDeleter deleter;
    fs::remove(test_file_);
    EXPECT_THROW(
        deleter.verify(test_file_.string(), OverwritePattern::ZERO),
        std::runtime_error
    );
}