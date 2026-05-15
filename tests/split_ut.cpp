#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <sstream>
#include <vector>

TEST(ReadTest, ByNewLine) {
    std::vector<std::stringstream> files(2);
    files[0] << "1\n2\n3\n4\n5";
    files[1] << "6\n7\n8\n9\n10";
    auto result = AsDataFlow(files) | Split("\n") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("1", "2", "3", "4", "5", "6", "7", "8", "9", "10"));
}

TEST(ReadTest, BySpace) {
    std::vector<std::stringstream> files(2);
    files[0] << "1 2 3 4 5";
    files[1] << "6 7 8 9 10";
    auto result = AsDataFlow(files) | Split(" ") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("1", "2", "3", "4", "5", "6", "7", "8", "9", "10"));
}

TEST(SplitTest, MultipleDelimiters) {
    std::vector<std::stringstream> files(1);
    files[0] << "hello,world;foo bar";
    auto result = AsDataFlow(files) | Split(",; ") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("hello", "world", "foo", "bar"));
}
 
TEST(SplitTest, MixedDelimitersNewlineAndSpace) {
    std::vector<std::stringstream> files(1);
    files[0] << "a b\nc\nd e";
    auto result = AsDataFlow(files) | Split(" \n") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("a", "b", "c", "d", "e"));
}
 
TEST(SplitTest, ConsecutiveDelimitersProduceEmptyTokens) {
    std::vector<std::stringstream> files(1);
    files[0] << "a,,b";
    auto result = AsDataFlow(files) | Split(",") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("a", "", "b"));
}
 
TEST(SplitTest, LeadingDelimiterProducesEmptyToken) {
    std::vector<std::stringstream> files(1);
    files[0] << ",a,b";
    auto result = AsDataFlow(files) | Split(",") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("", "a", "b"));
}
 
TEST(SplitTest, TrailingDelimiterProducesEmptyToken) {
    std::vector<std::stringstream> files(1);
    files[0] << "a,b,";
    auto result = AsDataFlow(files) | Split(",") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("a", "b", ""));
}
 
TEST(SplitTest, SingleToken) {
    std::vector<std::stringstream> files(1);
    files[0] << "hello";
    auto result = AsDataFlow(files) | Split(",") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("hello"));
}
 
TEST(SplitTest, SingleDelimiterOnly) {
    std::vector<std::stringstream> files(1);
    files[0] << ",";
    auto result = AsDataFlow(files) | Split(",") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("", ""));
}
 
TEST(SplitTest, OnlyDelimiters) {
    std::vector<std::stringstream> files(1);
    files[0] << ",,,";
    auto result = AsDataFlow(files) | Split(",") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("", "", "", ""));
}
 
TEST(SplitTest, EmptyStream) {
    std::vector<std::stringstream> files(1);
    files[0] << "";
    auto result = AsDataFlow(files) | Split(",") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(""));
}
 
TEST(SplitTest, EmptyStreamAmongNonEmpty) {
    std::vector<std::stringstream> files(3);
    files[0] << "a,b";
    files[1] << "";
    files[2] << "c,d";
    auto result = AsDataFlow(files) | Split(",") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("a", "b", "", "c", "d"));
}
 
TEST(SplitTest, AllEmptyStreams) {
    std::vector<std::stringstream> files(3);
    files[0] << "";
    files[1] << "";
    files[2] << "";
    auto result = AsDataFlow(files) | Split(",") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("", "", ""));
}
 
TEST(SplitTest, NoStreams) {
    std::vector<std::stringstream> files(0);
    auto result = AsDataFlow(files) | Split(",") | AsVector();
    ASSERT_THAT(result, testing::IsEmpty());
}
 
TEST(SplitTest, ThreeStreams) {
    std::vector<std::stringstream> files(3);
    files[0] << "a b";
    files[1] << "c d";
    files[2] << "e f";
    auto result = AsDataFlow(files) | Split(" ") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("a", "b", "c", "d", "e", "f"));
}
 
TEST(SplitTest, SingleStreamSingleElement) {
    std::vector<std::stringstream> files(1);
    files[0] << "only";
    auto result = AsDataFlow(files) | Split(" ") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("only"));
}
  
TEST(SplitTest, DelimiterNotPresentInStream) {
    std::vector<std::stringstream> files(1);
    files[0] << "hello world";
    auto result = AsDataFlow(files) | Split(",") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("hello world"));
}
  
TEST(SplitTest, SplitThenTransform) {
    std::vector<std::stringstream> files(1);
    files[0] << "1 2 3";
    auto result = AsDataFlow(files)
        | Split(" ")
        | Transform([](const std::string& s) { return std::stoi(s); })
        | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(1, 2, 3));
}
  
TEST(SplitTest, SplitThenFilter) {
    std::vector<std::stringstream> files(1);
    files[0] << "cat dog bird";
    auto result = AsDataFlow(files)
        | Split(" ")
        | Filter([](const std::string& s) { return s.size() > 3; })
        | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("bird"));
}
 
TEST(SplitTest, TokenCount) {
    std::vector<std::stringstream> files(1);
    files[0] << "a,b,c,d,e";
    auto result = AsDataFlow(files) | Split(",") | AsVector();
    ASSERT_EQ(result.size(), 5u);
}
  
TEST(SplitTest, LongStringManyTokens) {
    std::vector<std::stringstream> files(1);
    std::string content;
    for (int i = 0; i < 1000; ++i) {
        content += std::to_string(i);
        if (i != 999) content += ",";
    }
    files[0] << content;
    auto result = AsDataFlow(files) | Split(",") | AsVector();
    ASSERT_EQ(result.size(), 1000u);
    ASSERT_EQ(result[0], "0");
    ASSERT_EQ(result[999], "999");
}