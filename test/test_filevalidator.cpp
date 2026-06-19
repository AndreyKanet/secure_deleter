#include <gtest/gtest.h>
#include <filesystem>
#include <fstream>
#include "core/FileValidator.h"

namespace fs = std::filesystem;

class FileValidatorTest : public ::testing::Test {
protected:
    void SetUp() override {
        test_dir_ = fs::temp_directory_path() / "secure_deleter_test";
        fs::create_directory(test_dir_);
        valid_file_ = test_dir_ / "valid.txt";
        std::ofstream(valid_file_) << "content";
    }

    void TearDown() override {
        fs::remove_all(test_dir_);
    }

    fs::path test_dir_;
    fs::path valid_file_;
};

TEST_F(FileValidatorTest, ValidRegularFile) {
    FileValidator validator;
    auto result = validator.validate(valid_file_.string());
    EXPECT_EQ(result, FileValidationResult::OK);
}

TEST_F(FileValidatorTest, NonExistentFile) {
    FileValidator validator;
    auto result = validator.validate((test_dir_ / "nonexist").string());
    EXPECT_EQ(result, FileValidationResult::ERR);
}
TEST_F(FileValidatorTest, DirectoryInsteadOfFile) {
    FileValidator validator;
    auto result = validator.validate(test_dir_.string());
    EXPECT_EQ(result, FileValidationResult::SKIP);
}

TEST_F(FileValidatorTest, OpenFileExclusive) {
    FileValidator validator;

    std::fstream lock(valid_file_, std::ios::in | std::ios::out);
    auto result = validator.validate(valid_file_.string());
    EXPECT_EQ(result, FileValidationResult::SKIP);
    lock.close();

    result = validator.validate(valid_file_.string());
    EXPECT_EQ(result, FileValidationResult::OK);
}