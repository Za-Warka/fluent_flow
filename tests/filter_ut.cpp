#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

TEST(FilterTest, FilterEven) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    auto result = AsDataFlow(input) | Filter([](int x) { return x % 2 == 0; }) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(2, 4));
}

TEST(FilterTest, FilterUpperCase) {
    std::vector<std::string> input = {"hello", "world", "HELLO", "WORLD"};
    auto result =
        AsDataFlow(input)
            | Filter([](const std::string& x) { return std::all_of(x.begin(), x.end(), [](char c) { return std::isupper(c); }); })
            | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("HELLO", "WORLD"));
}

TEST(FilterTest, EmptyInput) {
    std::vector<int> input = {};
    auto result = AsDataFlow(input) | Filter([](int x) { return x > 0; }) | AsVector();
    ASSERT_THAT(result, testing::IsEmpty());
}

TEST(FilterTest, AllPass) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    auto result = AsDataFlow(input) | Filter([](int x) { return x > 0; }) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(1, 2, 3, 4, 5));
}

TEST(FilterTest, NonePass) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    auto result = AsDataFlow(input) | Filter([](int x) { return x > 100; }) | AsVector();
    ASSERT_THAT(result, testing::IsEmpty());
}

TEST(FilterTest, SingleElementPasses) {
    std::vector<int> input = {7};
    auto result = AsDataFlow(input) | Filter([](int x) { return x == 7; }) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(7));
}

TEST(FilterTest, SingleElementFiltered) {
    std::vector<int> input = {7};
    auto result = AsDataFlow(input) | Filter([](int x) { return x == 0; }) | AsVector();
    ASSERT_THAT(result, testing::IsEmpty());
}

TEST(FilterTest, PreservesOrder) {
    std::vector<int> input = {5, 1, 4, 2, 3};
    auto result = AsDataFlow(input) | Filter([](int x) { return x > 2; }) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(5, 4, 3));
}

TEST(FilterTest, LeadingElementsFiltered) {
    std::vector<int> input = {1, 2, 10, 11, 12};
    auto result = AsDataFlow(input) | Filter([](int x) { return x > 5; }) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(10, 11, 12));
}

TEST(FilterTest, TrailingElementsFiltered) {
    std::vector<int> input = {10, 11, 12, 1, 2};
    auto result = AsDataFlow(input) | Filter([](int x) { return x > 5; }) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(10, 11, 12));
}

TEST(FilterTest, FilterOdd) {
    std::vector<int> input = {1, 2, 3, 4, 5, 6};
    auto result = AsDataFlow(input) | Filter([](int x) { return x % 2 != 0; }) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(1, 3, 5));
}

TEST(FilterTest, FilterByLength) {
    std::vector<std::string> input = {"a", "bb", "ccc", "dd", "e"};
    auto result = AsDataFlow(input) | Filter([](const std::string& s) { return s.size() >= 2; }) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("bb", "ccc", "dd"));
}

TEST(FilterTest, FilterNegativeNumbers) {
    std::vector<int> input = {-3, -1, 0, 1, 3};
    auto result = AsDataFlow(input) | Filter([](int x) { return x < 0; }) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(-3, -1));
}

TEST(FilterTest, ChainedFilters) {
    std::vector<int> input = {1, 2, 3, 4, 5, 6, 7, 8};
    auto result = AsDataFlow(input)
        | Filter([](int x) { return x % 2 == 0; })
        | Filter([](int x) { return x > 4; })
        | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(6, 8));
}

TEST(FilterTest, FilterThenTransform) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    auto result = AsDataFlow(input)
        | Filter([](int x) { return x % 2 == 0; })
        | Transform([](int x) { return x * x; })
        | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(4, 16));
}

TEST(FilterTest, TransformThenFilter) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    auto result = AsDataFlow(input)
        | Transform([](int x) { return x * 2; })
        | Filter([](int x) { return x > 6; })
        | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(8, 10));
}

TEST(FilterTest, ResultSizeCorrect) {
    std::vector<int> input = {1, 2, 3, 4, 5, 6};
    auto result = AsDataFlow(input) | Filter([](int x) { return x % 2 == 0; }) | AsVector();
    ASSERT_EQ(result.size(), 3u);
}
