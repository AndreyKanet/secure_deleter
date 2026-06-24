#include <gtest/gtest.h>
#include <filesystem>
#include <fstream>
#include "utils/BatchProcessor.h"
#include "core/SecureDeleter.h"
#include "utils/AuditLogger.h"

namespace fs = std::filesystem;

class BatchProcessorTest : public ::testing::Test {
protected:
    void SetUp() override {
        test_dir_ = fs::temp_directory_path() / "batch_test";
        fs::create_directory(test_dir_);

        for (int i = 0; i < 3; ++i) {
            auto f = test_dir_ / ("file" + std::to_string(i) + ".txt");
            std::ofstream(f) << "content" << i;
        }
        fs::create_directory(test_dir_ / "subdir");
        auto f2 = test_dir_ / "subdir" / "file3.bin";
        std::ofstream(f2) << "binary content";
    }

    void TearDown() override {
        fs::remove_all(test_dir_);
    }

    fs::path test_dir_;
};

TEST_F(BatchProcessorTest, ProcessDirectoryDeletesOnlyMatchingExtensions) {
    SecureDeleter deleter;
    AuditLogger logger;
    BatchProcessor processor(deleter, logger);

    processor.processDirectory(test_dir_.string(), OverwritePattern::ZERO, 1, ".txt", -1, -1);
    EXPECT_FALSE(fs::exists(test_dir_ / "file0.txt"));
    EXPECT_FALSE(fs::exists(test_dir_ / "file1.txt"));
    EXPECT_TRUE(fs::exists(test_dir_ / "subdir" / "file3.bin"));
}


TEST_F(BatchProcessorTest, CollectFilesWithExtension) {
    SecureDeleter deleter;
    AuditLogger logger;
    BatchProcessor processor(deleter, logger);
    long long totalSize = 0;
    auto files = processor.collectFiles(test_dir_.string(), ".txt", -1, -1, totalSize);
    EXPECT_EQ(files.size(), 3);
    for (const auto& f : files) {
        EXPECT_EQ(f.extension().string(), ".txt");
    }
}

TEST_F(BatchProcessorTest, ProcessDirectoryThrowsIfDirNotExists) {
    SecureDeleter deleter;
    AuditLogger logger;
    BatchProcessor processor(deleter, logger);
    EXPECT_THROW(
        processor.processDirectory("/this/dir/does/not/exist", OverwritePattern::ZERO, 1),
        std::runtime_error
    );
}
