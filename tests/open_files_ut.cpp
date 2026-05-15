#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

class OpenFilesTest : public ::testing::Test {
protected:
    void SetUp() override {
        root_ = fs::temp_directory_path() / ("open_files_ut_" + std::to_string(::getpid()) + "_" + std::to_string(counter_++));
        fs::create_directories(root_);
    }

    void TearDown() override {
        fs::remove_all(root_);
    }

    fs::path CreateFile(const std::string& name, const std::string& content) {
        auto path = root_ / name;
        std::ofstream(path) << content;
        return path;
    }

    static int counter_;
    fs::path root_;
};

int OpenFilesTest::counter_ = 0;

TEST_F(OpenFilesTest, SingleFileContent) {
    auto path = CreateFile("a.txt", "hello world");
    std::vector<fs::path> paths = {path};
    auto result = AsDataFlow(paths) | OpenFiles() | Split(" ") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("hello", "world"));
}

TEST_F(OpenFilesTest, MultipleFilesContent) {
    auto p1 = CreateFile("a.txt", "1 2 3");
    auto p2 = CreateFile("b.txt", "4 5 6");
    std::vector<fs::path> paths = {p1, p2};
    auto result = AsDataFlow(paths) | OpenFiles() | Split(" ") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("1", "2", "3", "4", "5", "6"));
}

TEST_F(OpenFilesTest, EmptyFileProducesEmptyToken) {
    auto path = CreateFile("empty.txt", "");
    std::vector<fs::path> paths = {path};
    auto result = AsDataFlow(paths) | OpenFiles() | Split(",") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(""));
}

TEST_F(OpenFilesTest, EmptyPathList) {
    std::vector<fs::path> paths = {};
    auto result = AsDataFlow(paths) | OpenFiles() | Split(" ") | AsVector();
    ASSERT_THAT(result, testing::IsEmpty());
}

TEST_F(OpenFilesTest, FileWithNewlines) {
    auto path = CreateFile("lines.txt", "line1\nline2\nline3");
    std::vector<fs::path> paths = {path};
    auto result = AsDataFlow(paths) | OpenFiles() | Split("\n") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("line1", "line2", "line3"));
}

TEST_F(OpenFilesTest, MultipleFilesWithNewlines) {
    auto p1 = CreateFile("a.txt", "a\nb");
    auto p2 = CreateFile("b.txt", "c\nd");
    std::vector<fs::path> paths = {p1, p2};
    auto result = AsDataFlow(paths) | OpenFiles() | Split("\n") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("a", "b", "c", "d"));
}

TEST_F(OpenFilesTest, FilesOpenedSequentially) {
    auto p1 = CreateFile("first.txt",  "aaa");
    auto p2 = CreateFile("second.txt", "bbb");
    auto p3 = CreateFile("third.txt",  "ccc");
    std::vector<fs::path> paths = {p1, p2, p3};
    std::vector<std::string> result;
    for (auto& stream : AsDataFlow(paths) | OpenFiles()) {
        std::string content(std::istreambuf_iterator<char>(stream), {});
        result.push_back(content);
    }
    ASSERT_THAT(result, testing::ElementsAre("aaa", "bbb", "ccc"));
}

TEST_F(OpenFilesTest, FilterAfterOpenFiles) {
    auto p1 = CreateFile("a.txt", "apple\nbanana\napricot");
    std::vector<fs::path> paths = {p1};
    auto result = AsDataFlow(paths)
        | OpenFiles()
        | Split("\n")
        | Filter([](const std::string& s) { return s[0] == 'a'; })
        | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("apple", "apricot"));
}

TEST_F(OpenFilesTest, TransformAfterOpenFiles) {
    auto p1 = CreateFile("nums.txt", "1\n2\n3");
    std::vector<fs::path> paths = {p1};
    auto result = AsDataFlow(paths)
        | OpenFiles()
        | Split("\n")
        | Transform([](const std::string& s) { return std::stoi(s); })
        | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(1, 2, 3));
}

TEST_F(OpenFilesTest, IteratorEndEquality) {
    auto path = CreateFile("a.txt", "x");
    std::vector<fs::path> paths = {path};
    auto flow = AsDataFlow(paths) | OpenFiles();
    auto it = flow.begin();
    auto end = flow.end();
    ASSERT_NE(it, end);
    ++it;
    ASSERT_EQ(it, end);
}