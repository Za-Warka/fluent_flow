#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

struct Student {
    uint64_t group_id;
    std::string name;

    bool operator==(const Student& other) const = default;
};

struct Group {
    uint64_t id;
    std::string name;

    bool operator==(const Group& other) const = default;
};

TEST(JoinTest, AllLeftMatchRight) {
    std::vector<Student> students = {{1, "Alice"}, {2, "Bob"}};
    std::vector<Group> groups = {{1, "Math"}, {2, "Physics"}};

    auto result = AsDataFlow(students)
        | Join(AsDataFlow(groups),
               [](const Student& s) { return s.group_id; },
               [](const Group& g) { return g.id; })
        | AsVector();

    ASSERT_THAT(result, testing::ElementsAre(
        JoinResult<Student, Group>{Student{1, "Alice"}, Group{1, "Math"}},
        JoinResult<Student, Group>{Student{2, "Bob"}, Group{2, "Physics"}}
    ));
}

TEST(JoinTest, NoLeftMatchRight) {
    std::vector<Student> students = {{9, "Alice"}, {8, "Bob"}};
    std::vector<Group> groups = {{1, "Math"}, {2, "Physics"}};

    auto result = AsDataFlow(students)
        | Join(AsDataFlow(groups),
               [](const Student& s) { return s.group_id; },
               [](const Group& g) { return g.id; })
        | AsVector();

    ASSERT_THAT(result, testing::ElementsAre(
        JoinResult<Student, Group>{Student{9, "Alice"}, std::nullopt},
        JoinResult<Student, Group>{Student{8, "Bob"}, std::nullopt}
    ));
}

TEST(JoinTest, EmptyLeftFlow) {
    std::vector<Student> students = {};
    std::vector<Group> groups = {{1, "Math"}};

    auto result = AsDataFlow(students)
        | Join(AsDataFlow(groups),
               [](const Student& s) { return s.group_id; },
               [](const Group& g) { return g.id; })
        | AsVector();

    ASSERT_THAT(result, testing::IsEmpty());
}

TEST(JoinTest, EmptyRightFlow) {
    std::vector<Student> students = {{1, "Alice"}, {2, "Bob"}};
    std::vector<Group> groups = {};

    auto result = AsDataFlow(students)
        | Join(AsDataFlow(groups),
               [](const Student& s) { return s.group_id; },
               [](const Group& g) { return g.id; })
        | AsVector();

    ASSERT_THAT(result, testing::ElementsAre(
        JoinResult<Student, Group>{Student{1, "Alice"}, std::nullopt},
        JoinResult<Student, Group>{Student{2, "Bob"}, std::nullopt}
    ));
}

TEST(JoinTest, BothFlowsEmpty) {
    std::vector<Student> students = {};
    std::vector<Group> groups = {};

    auto result = AsDataFlow(students)
        | Join(AsDataFlow(groups),
               [](const Student& s) { return s.group_id; },
               [](const Group& g) { return g.id; })
        | AsVector();

    ASSERT_THAT(result, testing::IsEmpty());
}

TEST(JoinTest, MultipleLeftSameKey) {
    std::vector<Student> students = {{1, "Alice"}, {1, "Bob"}, {1, "Charlie"}};
    std::vector<Group> groups = {{1, "Math"}};

    auto result = AsDataFlow(students)
        | Join(AsDataFlow(groups),
               [](const Student& s) { return s.group_id; },
               [](const Group& g) { return g.id; })
        | AsVector();

    ASSERT_THAT(result, testing::ElementsAre(
        JoinResult<Student, Group>{Student{1, "Alice"}, Group{1, "Math"}},
        JoinResult<Student, Group>{Student{1, "Bob"}, Group{1, "Math"}},
        JoinResult<Student, Group>{Student{1, "Charlie"}, Group{1, "Math"}}
    ));
}

TEST(JoinTest, PreservesLeftOrder) {
    std::vector<Student> students = {{3, "C"}, {1, "A"}, {2, "B"}};
    std::vector<Group> groups = {{1, "Math"}, {2, "Physics"}, {3, "Chemistry"}};

    auto result = AsDataFlow(students)
        | Join(AsDataFlow(groups),
               [](const Student& s) { return s.group_id; },
               [](const Group& g) { return g.id; })
        | AsVector();

    ASSERT_EQ(result[0].base.name, "C");
    ASSERT_EQ(result[1].base.name, "A");
    ASSERT_EQ(result[2].base.name, "B");
}

TEST(JoinTest, MixedMatchAndNullopt) {
    std::vector<Student> students = {{1, "Alice"}, {99, "Ghost"}, {2, "Bob"}};
    std::vector<Group> groups = {{1, "Math"}, {2, "Physics"}};

    auto result = AsDataFlow(students)
        | Join(AsDataFlow(groups),
               [](const Student& s) { return s.group_id; },
               [](const Group& g) { return g.id; })
        | AsVector();

    ASSERT_EQ(result[0].joined, (std::optional<Group>{Group{1, "Math"}}));
    ASSERT_EQ(result[1].joined, std::nullopt);
    ASSERT_EQ(result[2].joined, (std::optional<Group>{Group{2, "Physics"}}));
}

TEST(JoinTest, ResultSize) {
    std::vector<Student> students = {{1, "A"}, {2, "B"}, {3, "C"}};
    std::vector<Group> groups = {{1, "Math"}};

    auto result = AsDataFlow(students)
        | Join(AsDataFlow(groups),
               [](const Student& s) { return s.group_id; },
               [](const Group& g) { return g.id; })
        | AsVector();

    ASSERT_EQ(result.size(), 3u);
}

TEST(JoinTest, KVJoinAllMatch) {
    std::vector<KV<int, std::string>> left  = {{0, "a"}, {1, "b"}, {2, "c"}};
    std::vector<KV<int, std::string>> right = {{0, "x"}, {1, "y"}, {2, "z"}};

    auto result = AsDataFlow(left) | Join(AsDataFlow(right)) | AsVector();

    ASSERT_THAT(result, testing::ElementsAre(
        JoinResult<std::string, std::string>{"a", "x"},
        JoinResult<std::string, std::string>{"b", "y"},
        JoinResult<std::string, std::string>{"c", "z"}
    ));
}

TEST(JoinTest, KVJoinPartialMatch) {
    std::vector<KV<int, std::string>> left  = {{0, "a"}, {1, "b"}, {2, "c"}};
    std::vector<KV<int, std::string>> right = {{0, "x"}, {2, "z"}};

    auto result = AsDataFlow(left) | Join(AsDataFlow(right)) | AsVector();

    ASSERT_THAT(result, testing::ElementsAre(
        JoinResult<std::string, std::string>{"a", "x"},
        JoinResult<std::string, std::string>{"b", std::nullopt},
        JoinResult<std::string, std::string>{"c", "z"}
    ));
}

TEST(JoinTest, KVJoinNoMatch) {
    std::vector<KV<int, std::string>> left  = {{1, "a"}, {2, "b"}};
    std::vector<KV<int, std::string>> right = {{9, "x"}, {8, "y"}};

    auto result = AsDataFlow(left) | Join(AsDataFlow(right)) | AsVector();

    ASSERT_THAT(result, testing::ElementsAre(
        JoinResult<std::string, std::string>{"a", std::nullopt},
        JoinResult<std::string, std::string>{"b", std::nullopt}
    ));
}
