#pragma once
#include <expected>
#include <vector>
#include <utility>


template<typename T>
class OwningAdapter {
public:
    explicit OwningAdapter(std::vector<T> data) : data_(std::move(data)) {}

    auto begin() {
        return data_.begin();
    }

    auto end() {
        return data_.end();
    }

private:
    std::vector<T> data_;
};


class SplitExpectedClosure {};

inline SplitExpectedClosure SplitExpected() {
    return SplitExpectedClosure{};
}

template<typename Range>
auto operator|(Range&& range, SplitExpectedClosure&&) {
    using ExpectedT = std::decay_t<decltype(*range.begin())>;
    using ValueT = typename ExpectedT::value_type;
    using ErrorT = typename ExpectedT::error_type;

    std::vector<ValueT> values;
    std::vector<ErrorT> errors;

    for (auto&& elem : range) {
        if (elem.has_value()) {
            values.push_back(elem.value());
        } else {
            errors.push_back(elem.error());
        }
    }

    return std::make_pair(
        OwningAdapter<ErrorT>(std::move(errors)),
        OwningAdapter<ValueT>(std::move(values)));
}