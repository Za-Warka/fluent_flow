#include <processing.h>

#include <gtest/gtest.h>

#include <sstream>
#include <vector>

TEST(WriteTest, Write) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    std::stringstream file_emulator;
    AsDataFlow(input) | Write(file_emulator, '|');
    ASSERT_EQ(file_emulator.str(), "1|2|3|4|5|");
}

TEST(WriteTest, CharDelimiter) {
    std::vector<int> input = {1, 2, 3};
    std::stringstream ss;
    AsDataFlow(input) | Write(ss, ',');
    ASSERT_EQ(ss.str(), "1,2,3,");
}

TEST(WriteTest, StringDelimiter) {
    std::vector<int> input = {1, 2, 3};
    std::stringstream ss;
    AsDataFlow(input) | Write(ss, " -> ");
    ASSERT_EQ(ss.str(), "1 -> 2 -> 3 -> ");
}

TEST(WriteTest, NewlineDelimiter) {
    std::vector<std::string> input = {"a", "b", "c"};
    std::stringstream ss;
    AsDataFlow(input) | Write(ss, '\n');
    ASSERT_EQ(ss.str(), "a\nb\nc\n");
}

TEST(WriteTest, EmptyInput) {
    std::vector<int> input = {};
    std::stringstream ss;
    AsDataFlow(input) | Write(ss, '|');
    ASSERT_EQ(ss.str(), "");
}

TEST(WriteTest, SingleElement) {
    std::vector<int> input = {42};
    std::stringstream ss;
    AsDataFlow(input) | Write(ss, '|');
    ASSERT_EQ(ss.str(), "42|");
}

TEST(WriteTest, StringElements) {
    std::vector<std::string> input = {"hello", "world"};
    std::stringstream ss;
    AsDataFlow(input) | Write(ss, ' ');
    ASSERT_EQ(ss.str(), "hello world ");
}

TEST(WriteTest, WritesToCorrectStream) {
    std::vector<int> input = {1, 2};
    std::stringstream ss1;
    std::stringstream ss2;
    AsDataFlow(input) | Write(ss1, '|');
    ASSERT_EQ(ss1.str(), "1|2|");
    ASSERT_EQ(ss2.str(), "");
}

TEST(WriteTest, AppendsToPreviousContent) {
    std::vector<int> input = {4, 5};
    std::stringstream ss;
    ss << "123";
    AsDataFlow(input) | Write(ss, '|');
    ASSERT_EQ(ss.str(), "1234|5|");
}

TEST(WriteTest, AfterFilter) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    std::stringstream ss;
    AsDataFlow(input) | Filter([](int x) { return x % 2 == 0; }) | Write(ss, '|');
    ASSERT_EQ(ss.str(), "2|4|");
}

TEST(WriteTest, AfterTransform) {
    std::vector<int> input = {1, 2, 3};
    std::stringstream ss;
    AsDataFlow(input) | Transform([](int x) { return x * 10; }) | Write(ss, '-');
    ASSERT_EQ(ss.str(), "10-20-30-");
}

TEST(WriteTest, AfterSplit) {
    std::vector<std::stringstream> files(1);
    files[0] << "a b c";
    std::stringstream ss;
    AsDataFlow(files) | Split(" ") | Write(ss, '|');
    ASSERT_EQ(ss.str(), "a|b|c|");
}
