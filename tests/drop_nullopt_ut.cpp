#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <optional>
#include <vector>

TEST(DropNulloptTest, DropNullopt) {
    std::vector<std::optional<int>> input = {1, std::nullopt, 3, std::nullopt, 5};
    auto result = AsDataFlow(input) | DropNullopt() | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(1, 3, 5));
}

TEST(DropNulloptTest, AllNullopt) {
    std::vector<std::optional<int>> input = {std::nullopt, std::nullopt, std::nullopt};
    auto result = AsDataFlow(input) | DropNullopt() | AsVector();
    ASSERT_THAT(result, testing::IsEmpty());
}

TEST(DropNulloptTest, NoNullopt) {
    std::vector<std::optional<int>> input = {1, 2, 3, 4, 5};
    auto result = AsDataFlow(input) | DropNullopt() | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(1, 2, 3, 4, 5));
}

TEST(DropNulloptTest, EmptyInput) {
    std::vector<std::optional<int>> input = {};
    auto result = AsDataFlow(input) | DropNullopt() | AsVector();
    ASSERT_THAT(result, testing::IsEmpty());
}

TEST(DropNulloptTest, SingleValue) {
    std::vector<std::optional<int>> input = {42};
    auto result = AsDataFlow(input) | DropNullopt() | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(42));
}

TEST(DropNulloptTest, SingleNullopt) {
    std::vector<std::optional<int>> input = {std::nullopt};
    auto result = AsDataFlow(input) | DropNullopt() | AsVector();
    ASSERT_THAT(result, testing::IsEmpty());
}

TEST(DropNulloptTest, LeadingNullopt) {
    std::vector<std::optional<int>> input = {std::nullopt, std::nullopt, 1, 2, 3};
    auto result = AsDataFlow(input) | DropNullopt() | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(1, 2, 3));
}

TEST(DropNulloptTest, TrailingNullopt) {
    std::vector<std::optional<int>> input = {1, 2, 3, std::nullopt, std::nullopt};
    auto result = AsDataFlow(input) | DropNullopt() | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(1, 2, 3));
}

TEST(DropNulloptTest, ConsecutiveNullopt) {
    std::vector<std::optional<int>> input = {1, std::nullopt, std::nullopt, std::nullopt, 2};
    auto result = AsDataFlow(input) | DropNullopt() | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(1, 2));
}

TEST(DropNulloptTest, PreservesOrder) {
    std::vector<std::optional<int>> input = {3, std::nullopt, 1, std::nullopt, 2};
    auto result = AsDataFlow(input) | DropNullopt() | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(3, 1, 2));
}

TEST(DropNulloptTest, StringOptional) {
    std::vector<std::optional<std::string>> input = {"hello", std::nullopt, "world"};
    auto result = AsDataFlow(input) | DropNullopt() | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("hello", "world"));
}

TEST(DropNulloptTest, ThenTransform) {
    std::vector<std::optional<int>> input = {1, std::nullopt, 2, std::nullopt, 3};
    auto result = AsDataFlow(input)
        | DropNullopt()
        | Transform([](int x) { return x * 10; })
        | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(10, 20, 30));
}

TEST(DropNulloptTest, ThenFilter) {
    std::vector<std::optional<int>> input = {1, std::nullopt, 2, std::nullopt, 3, 4};
    auto result = AsDataFlow(input)
        | DropNullopt()
        | Filter([](int x) { return x % 2 == 0; })
        | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(2, 4));
}

TEST(DropNulloptTest, ResultSizeCorrect) {
    std::vector<std::optional<int>> input = {1, std::nullopt, 2, std::nullopt, 3};
    auto result = AsDataFlow(input) | DropNullopt() | AsVector();
    ASSERT_EQ(result.size(), 3u);
}