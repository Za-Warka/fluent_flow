#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <list>
#include <deque>
#include <numeric>
#include <vector>

TEST(FlowConvertionsTest, AsDataFlow) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    auto flow = AsDataFlow(input);
    ASSERT_THAT(flow, testing::ElementsAre(1, 2, 3, 4, 5));
}

TEST(FlowConvertionsTest, AsVector) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    auto result = AsDataFlow(input) | AsVector();
    ASSERT_THAT(result, testing::ElementsAreArray(std::vector<int>{1, 2, 3, 4, 5}));
}

TEST(FlowConvertionsTest, EmptyContainer) {
    std::vector<int> input = {};
    auto result = AsDataFlow(input) | AsVector();
    ASSERT_THAT(result, testing::IsEmpty());
}

TEST(FlowConvertionsTest, SingleElement) {
    std::vector<int> input = {42};
    auto result = AsDataFlow(input) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(42));
}

TEST(FlowConvertionsTest, StringVector) {
    std::vector<std::string> input = {"hello", "world"};
    auto result = AsDataFlow(input) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("hello", "world"));
}

TEST(FlowConvertionsTest, PreservesOrder) {
    std::vector<int> input = {5, 3, 1, 4, 2};
    auto result = AsDataFlow(input) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(5, 3, 1, 4, 2));
}

TEST(FlowConvertionsTest, PreservesDuplicates) {
    std::vector<int> input = {1, 1, 2, 2, 3};
    auto result = AsDataFlow(input) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(1, 1, 2, 2, 3));
}

TEST(FlowConvertionsTest, DoesNotModifyOriginalContainer) {
    std::vector<int> input = {1, 2, 3};
    auto flow = AsDataFlow(input);
    auto result = flow | AsVector();
    ASSERT_THAT(input, testing::ElementsAre(1, 2, 3));
}

TEST(FlowConvertionsTest, CanIterateWithRangeFor) {
    std::vector<int> input = {1, 2, 3};
    std::vector<int> result;
    for (auto&& elem : AsDataFlow(input)) {
        result.push_back(elem);
    }
    ASSERT_THAT(result, testing::ElementsAre(1, 2, 3));
}

TEST(FlowConvertionsTest, LargeContainer) {
    std::vector<int> input(10000);
    std::iota(input.begin(), input.end(), 0);
    auto result = AsDataFlow(input) | AsVector();
    ASSERT_EQ(result.size(), 10000u);
    ASSERT_EQ(result.front(), 0);
    ASSERT_EQ(result.back(), 9999);
}

TEST(FlowConvertionsTest, WithList) {
    std::list<int> input = {1, 2, 3, 4, 5};
    auto result = AsDataFlow(input) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(1, 2, 3, 4, 5));
}

TEST(FlowConvertionsTest, WithDeque) {
    std::deque<int> input = {10, 20, 30};
    auto result = AsDataFlow(input) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(10, 20, 30));
}

TEST(FlowConvertionsTest, AsDataFlowThenFilter) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    auto result = AsDataFlow(input) | Filter([](int x) { return x % 2 == 0; }) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(2, 4));
}

TEST(FlowConvertionsTest, AsDataFlowThenTransform) {
    std::vector<int> input = {1, 2, 3};
    auto result = AsDataFlow(input) | Transform([](int x) { return x * 10; }) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(10, 20, 30));
}

TEST(FlowConvertionsTest, AsVectorEmpty) {
    std::vector<int> input = {};
    auto result = AsDataFlow(input) | AsVector();
    ASSERT_THAT(result, testing::IsEmpty());
}

TEST(FlowConvertionsTest, AsVectorSingleElement) {
    std::vector<int> input = {99};
    auto result = AsDataFlow(input) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(99));
}

TEST(FlowConvertionsTest, AsVectorPreservesOrder) {
    std::vector<int> input = {5, 3, 1, 4, 2};
    auto result = AsDataFlow(input) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(5, 3, 1, 4, 2));
}

TEST(FlowConvertionsTest, AsVectorPreservesDuplicates) {
    std::vector<int> input = {7, 7, 7};
    auto result = AsDataFlow(input) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(7, 7, 7));
}

TEST(FlowConvertionsTest, AsVectorReturnsCorrectType) {
    std::vector<std::string> input = {"a", "b", "c"};
    auto result = AsDataFlow(input) | AsVector();
    static_assert(std::is_same_v<decltype(result), std::vector<std::string>>);
    ASSERT_THAT(result, testing::ElementsAre("a", "b", "c"));
}

TEST(FlowConvertionsTest, AsVectorAfterFilter) {
    std::vector<int> input = {1, 2, 3, 4, 5, 6};
    auto result = AsDataFlow(input) | Filter([](int x) { return x > 3; }) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(4, 5, 6));
}

TEST(FlowConvertionsTest, AsVectorAfterTransform) {
    std::vector<int> input = {1, 2, 3};
    auto result = AsDataFlow(input) | Transform([](int x) { return std::to_string(x); }) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("1", "2", "3"));
}

TEST(FlowConvertionsTest, AsVectorAfterFilterAllOut) {
    std::vector<int> input = {1, 2, 3};
    auto result = AsDataFlow(input) | Filter([](int x) { return x > 100; }) | AsVector();
    ASSERT_THAT(result, testing::IsEmpty());
}

TEST(FlowConvertionsTest, AsVectorSizeMatchesInput) {
    std::vector<int> input(500, 1);
    auto result = AsDataFlow(input) | AsVector();
    ASSERT_EQ(result.size(), 500u);
}

TEST(FlowConvertionsTest, AsVectorChainedTransforms) {
    std::vector<int> input = {1, 2, 3};
    auto result = AsDataFlow(input)
        | Transform([](int x) { return x * 2; })
        | Transform([](int x) { return x + 1; })
        | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(3, 5, 7));
}