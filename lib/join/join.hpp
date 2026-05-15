#pragma once
#include <unordered_map>
#include <optional>
#include <vector>


template <typename Key, typename Value>
struct KV {
    Key key;
    Value value;
};

template <typename Base, typename Joined>
struct JoinResult {
    Base base;
    std::optional<Joined> joined;

    bool operator==(const JoinResult& other) const {
        return base == other.base && joined == other.joined;
    }
};

template<typename Right, typename LSelect, typename RSelect, typename LValue, typename RValue>
class JoinClosure {
public:
    JoinClosure(Right right, LSelect l_selector, RSelect r_selector,
                LValue l_value, RValue r_value) :
        right_(right), l_selector_(l_selector), r_selector_(r_selector),
        l_value_(l_value), r_value_(r_value) {}

    Right right_;
    LSelect l_selector_;
    RSelect r_selector_;
    LValue l_value_;
    RValue r_value_;
};

template<typename Right, typename LSelect, typename RSelect>
auto Join(Right&& right, LSelect&& l_selector, RSelect&& r_selector) {
    auto l_value = [](const auto& elem) -> const auto& { return elem; };
    auto r_value = [](const auto& elem) -> const auto& { return elem; };
    return JoinClosure<
        std::decay_t<Right>,
        std::decay_t<LSelect>,
        std::decay_t<RSelect>,
        decltype(l_value),
        decltype(r_value)>(
        std::forward<Right>(right),
        std::forward<LSelect>(l_selector),
        std::forward<RSelect>(r_selector),
        l_value, r_value);
}

template<typename Right>
auto Join(Right&& right) {
    auto kv_selector = [](const auto& kv) { return kv.key; };
    auto kv_value    = [](const auto& kv) -> const auto& { return kv.value; };
    return JoinClosure<
        std::decay_t<Right>,
        decltype(kv_selector),
        decltype(kv_selector),
        decltype(kv_value),
        decltype(kv_value)>(
        std::forward<Right>(right),
        kv_selector, kv_selector,
        kv_value, kv_value);
}

template<typename Left, typename Right, typename LSelect, typename RSelect, typename LValue, typename RValue>
auto operator|(Left&& left, JoinClosure<Right, LSelect, RSelect, LValue, RValue>&& join) {
    using LeftV   = std::decay_t<decltype(join.l_value_(*left.begin()))>;
    using RightV  = std::decay_t<decltype(join.r_value_(*join.right_.begin()))>;
    using RightKey = std::decay_t<decltype(join.r_selector_(*join.right_.begin()))>;

    std::unordered_map<RightKey, RightV> rights;
    for (auto&& elem : join.right_) {
        rights[join.r_selector_(elem)] = join.r_value_(elem);
    }

    std::vector<JoinResult<LeftV, RightV>> res;
    for (auto&& elem : left) {
        auto key = join.l_selector_(elem);
        auto lv  = join.l_value_(elem);
        if (rights.find(key) == rights.end()) {
            res.push_back(JoinResult<LeftV, RightV>{lv, std::nullopt});
        } else {
            res.push_back(JoinResult<LeftV, RightV>{lv, rights[key]});
        }
    }
    return res;
}