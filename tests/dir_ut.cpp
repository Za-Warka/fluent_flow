#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

class DirTest : public ::testing::Test {
protected:
    void SetUp() override {
        root_ = fs::temp_directory_path() / ("dir_ut_" + std::to_string(::getpid()) + "_" + std::to_string(test_counter_++));
        fs::create_directories(root_);
    }

    void TearDown() override {
        fs::remove_all(root_);
    }

    void CreateFile(const fs::path& rel_path) {
        auto full = root_ / rel_path;
        fs::create_directories(full.parent_path());
        std::ofstream(full).close();
    }

    std::vector<std::string> CollectNames(bool recursive = false) {
        std::vector<std::string> names;
        for (auto&& p : Dir(root_.string(), recursive)) {
            names.push_back(p.filename().string());
        }
        std::sort(names.begin(), names.end());
        return names;
    }

    std::vector<fs::path> CollectPaths(bool recursive = false) {
        std::vector<fs::path> result;
        for (auto&& p : Dir(root_.string(), recursive)) {
            result.push_back(p);
        }
        std::sort(result.begin(), result.end());
        return result;
    }

    fs::path root_;
    static int test_counter_;
};

int DirTest::test_counter_ = 0;

TEST_F(DirTest, EmptyDirectory) {
    ASSERT_THAT(CollectPaths(), testing::IsEmpty());
}

TEST_F(DirTest, EmptyDirBeginEqualsEnd) {
    Dir d(root_.string(), false);
    ASSERT_EQ(d.begin(), d.end());
}

TEST_F(DirTest, SingleFile) {
    CreateFile("file.txt");
    ASSERT_THAT(CollectNames(), testing::ElementsAre("file.txt"));
}

TEST_F(DirTest, MultipleFilesFlat) {
    CreateFile("a.txt");
    CreateFile("b.txt");
    CreateFile("c.txt");
    ASSERT_THAT(CollectNames(), testing::UnorderedElementsAre("a.txt", "b.txt", "c.txt"));
}

TEST_F(DirTest, NonRecursiveDoesNotEnterSubdir) {
    CreateFile("top.txt");
    CreateFile("sub/nested.txt");
    auto names = CollectNames(false);
    ASSERT_THAT(names, testing::Contains("top.txt"));
    ASSERT_THAT(names, testing::Not(testing::Contains("nested.txt")));
}

TEST_F(DirTest, NonRecursiveReturnsSubdirAsEntry) {
    CreateFile("sub/nested.txt");
    ASSERT_THAT(CollectNames(false), testing::Contains("sub"));
}

TEST_F(DirTest, RecursiveFindsNestedFile) {
    CreateFile("sub/nested.txt");
    ASSERT_THAT(CollectNames(true), testing::Contains("nested.txt"));
}

TEST_F(DirTest, RecursiveFindsAllNestedFiles) {
    CreateFile("a.txt");
    CreateFile("sub/b.txt");
    CreateFile("sub/deep/c.txt");
    ASSERT_THAT(CollectNames(true), testing::IsSupersetOf({"a.txt", "b.txt", "c.txt"}));
}

TEST_F(DirTest, RecursiveCountsAllEntries) {
    CreateFile("a.txt");
    CreateFile("b.txt");
    CreateFile("sub/c.txt");
    CreateFile("sub/deep/d.txt");
    ASSERT_GE(CollectPaths(true).size(), 4u);
}

TEST_F(DirTest, EndIteratorEquality) {
    CreateFile("a.txt");
    Dir d(root_.string(), false);
    auto it = d.begin();
    auto end = d.end();
    ASSERT_NE(it, end);
    ++it;
    ASSERT_EQ(it, end);
}

TEST_F(DirTest, FilterByExtension) {
    CreateFile("a.txt");
    CreateFile("b.cpp");
    CreateFile("c.txt");
    std::vector<fs::path> result;
    for (auto&& p : Dir(root_.string(), false)
            | Filter([](const fs::path& p) { return p.extension() == ".txt"; })) {
        result.push_back(p);
    }
    ASSERT_EQ(result.size(), 2u);
    for (auto&& p : result) {
        ASSERT_EQ(p.extension(), ".txt");
    }
}

TEST_F(DirTest, RecursiveFilterByExtension) {
    CreateFile("a.txt");
    CreateFile("sub/b.txt");
    CreateFile("sub/c.cpp");
    std::vector<std::string> names;
    for (auto&& p : Dir(root_.string(), true)
            | Filter([](const fs::path& p) { return p.extension() == ".txt"; })) {
        names.push_back(p.filename().string());
    }
    ASSERT_THAT(names, testing::UnorderedElementsAre("a.txt", "b.txt"));
}

TEST_F(DirTest, TransformToFilename) {
    CreateFile("hello.txt");
    CreateFile("world.txt");
    std::vector<std::string> result;
    for (auto&& name : Dir(root_.string(), false)
            | Transform([](const fs::path& p) { return p.filename().string(); })) {
        result.push_back(name);
    }
    ASSERT_THAT(result, testing::UnorderedElementsAre("hello.txt", "world.txt"));
}