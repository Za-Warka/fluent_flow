#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

struct Employee {
    uint64_t department_id;
    std::string name;

    bool operator==(const Employee& other) const = default;
};

TEST(AggregateByKeyTest, CountingAggregatedValues) {
    std::vector<std::string> input = {"name4", "name0", "name1", "name0", "name2", "name0", "name1"};

    auto result =
        AsDataFlow(input)
            | AggregateByKey(
                std::size_t{0},
                [](const std::string&, std::size_t& accumulated) { ++accumulated; },
                [](const std::string& token) { return token; }
            )
            | AsVector();

    ASSERT_THAT(
        result,
        ::testing::ElementsAre(
            std::make_pair("name4", 1),
            std::make_pair("name0", 3),
            std::make_pair("name1", 2),
            std::make_pair("name2", 1)
        )
    );
}

TEST(AggregateByKeyTest, AggregatingWithSeveralOutputsForEachKey) {
    std::vector<Employee> employees = {
        {3, "name1"},
        {1, "name1"},
        {1, "name2"},
        {2, "name1"},
        {2, "name2"},
        {2, "name3"}
    };

    auto result =
        AsDataFlow(employees)
            | AggregateByKey(
                std::vector<Employee>{},
                [](const Employee& employee, std::vector<Employee>& accumulated) {
                    if (accumulated.size() == 2) {
                        return;
                    }
                    accumulated.push_back(employee);
                },
                [](const Employee& employee) { return employee.department_id; }
            )
            | AsVector();

    ASSERT_THAT(
        result,
        ::testing::ElementsAre(
            std::make_pair(3, std::vector<Employee>{Employee{3, "name1"}}),
            std::make_pair(1, std::vector<Employee>{Employee{1, "name1"}, Employee{1, "name2"}}),
            std::make_pair(2, std::vector<Employee>{Employee{2, "name1"}, Employee{2, "name2"}})
        )
    );
}

TEST(AggregateByKeyTest, SingleElement) {
    std::vector<std::string> input = {"only"};
    auto result =
        AsDataFlow(input)
            | AggregateByKey(
                std::size_t{0},
                [](const std::string&, std::size_t& acc) { ++acc; },
                [](const std::string& s) { return s; }
            )
            | AsVector();
    ASSERT_THAT(result, ::testing::ElementsAre(std::make_pair("only", 1u)));
}
 
TEST(AggregateByKeyTest, AllUniqueKeys) {
    std::vector<std::string> input = {"a", "b", "c", "d"};
    auto result =
        AsDataFlow(input)
            | AggregateByKey(
                std::size_t{0},
                [](const std::string&, std::size_t& acc) { ++acc; },
                [](const std::string& s) { return s; }
            )
            | AsVector();
    ASSERT_THAT(result, ::testing::ElementsAre(
        std::make_pair("a", 1u),
        std::make_pair("b", 1u),
        std::make_pair("c", 1u),
        std::make_pair("d", 1u)
    ));
}
 
TEST(AggregateByKeyTest, AllSameKey) {
    std::vector<std::string> input = {"x", "x", "x", "x", "x"};
    auto result =
        AsDataFlow(input)
            | AggregateByKey(
                std::size_t{0},
                [](const std::string&, std::size_t& acc) { ++acc; },
                [](const std::string& s) { return s; }
            )
            | AsVector();
    ASSERT_THAT(result, ::testing::ElementsAre(std::make_pair("x", 5u)));
}
 
TEST(AggregateByKeyTest, PreservesInsertionOrder) {
    std::vector<int> input = {3, 1, 2, 1, 3, 2, 3};
    auto result =
        AsDataFlow(input)
            | AggregateByKey(
                std::size_t{0},
                [](const int&, std::size_t& acc) { ++acc; },
                [](const int& v) { return v; }
            )
            | AsVector();
    ASSERT_THAT(result, ::testing::ElementsAre(
        std::make_pair(3, 3u),
        std::make_pair(1, 2u),
        std::make_pair(2, 2u)
    ));
}
 
TEST(AggregateByKeyTest, IntegerKeys) {
    std::vector<int> input = {1, 2, 1, 3, 2, 1};
    auto result =
        AsDataFlow(input)
            | AggregateByKey(
                0,
                [](const int& v, int& acc) { acc += v; },
                [](const int& v) { return v; }
            )
            | AsVector();
    ASSERT_THAT(result, ::testing::ElementsAre(
        std::make_pair(1, 3),
        std::make_pair(2, 4),
        std::make_pair(3, 3)
    ));
}
 
TEST(AggregateByKeyTest, SumAggregator) {
    std::vector<std::pair<std::string, int>> input = {
        {"a", 1}, {"b", 2}, {"a", 3}, {"b", 4}, {"a", 5}
    };
    auto result =
        AsDataFlow(input)
            | AggregateByKey(
                0,
                [](const std::pair<std::string, int>& elem, int& acc) { acc += elem.second; },
                [](const std::pair<std::string, int>& elem) { return elem.first; }
            )
            | AsVector();
    ASSERT_THAT(result, ::testing::ElementsAre(
        std::make_pair("a", 9),
        std::make_pair("b", 6)
    ));
}
 
TEST(AggregateByKeyTest, CollectNamesPerDepartment) {
    std::vector<Employee> employees = {
        {1, "Alice"},
        {2, "Bob"},
        {1, "Charlie"},
        {2, "Dave"},
        {1, "Eve"}
    };
    auto result =
        AsDataFlow(employees)
            | AggregateByKey(
                std::vector<std::string>{},
                [](const Employee& e, std::vector<std::string>& acc) { acc.push_back(e.name); },
                [](const Employee& e) { return e.department_id; }
            )
            | AsVector();
    ASSERT_THAT(result, ::testing::ElementsAre(
        std::make_pair(1u, std::vector<std::string>{"Alice", "Charlie", "Eve"}),
        std::make_pair(2u, std::vector<std::string>{"Bob", "Dave"})
    ));
}
 
TEST(AggregateByKeyTest, SeedIsIndependentPerKey) {
    std::vector<std::string> input = {"a", "b", "a", "b"};
    auto result =
        AsDataFlow(input)
            | AggregateByKey(
                std::vector<std::string>{},
                [](const std::string& s, std::vector<std::string>& acc) { acc.push_back(s); },
                [](const std::string& s) { return s; }
            )
            | AsVector();
    ASSERT_THAT(result, ::testing::ElementsAre(
        std::make_pair("a", std::vector<std::string>{"a", "a"}),
        std::make_pair("b", std::vector<std::string>{"b", "b"})
    ));
}
 
TEST(AggregateByKeyTest, AggregatorWithCap) {
    std::vector<int> input = {1, 1, 1, 1, 1, 2, 2, 2};
    auto result =
        AsDataFlow(input)
            | AggregateByKey(
                std::size_t{0},
                [](const int&, std::size_t& acc) { if (acc < 3) ++acc; },
                [](const int& v) { return v; }
            )
            | AsVector();
    ASSERT_THAT(result, ::testing::ElementsAre(
        std::make_pair(1, 3u),
        std::make_pair(2, 3u)
    ));
}
 
TEST(AggregateByKeyTest, KeyByModulo) {
    std::vector<int> input = {1, 2, 3, 4, 5, 6};
    auto result =
        AsDataFlow(input)
            | AggregateByKey(
                std::size_t{0},
                [](const int&, std::size_t& acc) { ++acc; },
                [](const int& v) { return v % 2; }
            )
            | AsVector();
    ASSERT_THAT(result, ::testing::ElementsAre(
        std::make_pair(1, 3u),
        std::make_pair(0, 3u)
    ));
}
 
TEST(AggregateByKeyTest, ResultSizeEqualsUniqueKeys) {
    std::vector<int> input = {1, 2, 1, 3, 2, 1, 4};
    auto result =
        AsDataFlow(input)
            | AggregateByKey(
                std::size_t{0},
                [](const int&, std::size_t& acc) { ++acc; },
                [](const int& v) { return v; }
            )
            | AsVector();
    ASSERT_EQ(result.size(), 4u);
}
 
TEST(AggregateByKeyTest, LargeInput) {
    std::vector<int> input;
    for (int i = 0; i < 10000; ++i) {
        input.push_back(i % 100);
    }
    auto result =
        AsDataFlow(input)
            | AggregateByKey(
                std::size_t{0},
                [](const int&, std::size_t& acc) { ++acc; },
                [](const int& v) { return v; }
            )
            | AsVector();
    ASSERT_EQ(result.size(), 100u);
    for (const auto& [key, count] : result) {
        ASSERT_EQ(count, 100u);
    }
}