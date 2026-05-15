#include <processing.h>

#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include <vector>

TEST(OutTest, IntegersNoSeparator) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    std::stringstream ss;
    AsDataFlow(input) | Out(ss);
    ASSERT_EQ(ss.str(), "12345");
}

TEST(OutTest, StringsNoSeparator) {
    std::vector<std::string> input = {"hello", " ", "world"};
    std::stringstream ss;
    AsDataFlow(input) | Out(ss);
    ASSERT_EQ(ss.str(), "hello world");
}

TEST(OutTest, EmptyInput) {
    std::vector<int> input = {};
    std::stringstream ss;
    AsDataFlow(input) | Out(ss);
    ASSERT_EQ(ss.str(), "");
}

TEST(OutTest, SingleElement) {
    std::vector<int> input = {42};
    std::stringstream ss;
    AsDataFlow(input) | Out(ss);
    ASSERT_EQ(ss.str(), "42");
}

TEST(OutTest, AfterFilter) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    std::stringstream ss;
    AsDataFlow(input) | Filter([](int x) { return x % 2 == 0; }) | Out(ss);
    ASSERT_EQ(ss.str(), "24");
}

TEST(OutTest, AfterTransform) {
    std::vector<int> input = {1, 2, 3};
    std::stringstream ss;
    AsDataFlow(input) | Transform([](int x) { return x * 10; }) | Out(ss);
    ASSERT_EQ(ss.str(), "102030");
}

TEST(OutTest, WritesToCorrectStream) {
    std::vector<int> input = {1, 2, 3};
    std::stringstream ss1;
    std::stringstream ss2;
    AsDataFlow(input) | Out(ss1);
    ASSERT_EQ(ss1.str(), "123");
    ASSERT_EQ(ss2.str(), "");
}

TEST(OutTest, AppendsToPreviousContent) {
    std::vector<int> input = {4, 5};
    std::stringstream ss;
    ss << "123";
    AsDataFlow(input) | Out(ss);
    ASSERT_EQ(ss.str(), "12345");
}

TEST(OutTest, AfterSplit) {
    std::vector<std::stringstream> files(1);
    files[0] << "a b c";
    std::stringstream ss;
    AsDataFlow(files) | Split(" ") | Out(ss);
    ASSERT_EQ(ss.str(), "abc");
}