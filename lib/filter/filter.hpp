#pragma once
#include "iterator.hpp"
#include <string>
#include <utility>


template<typename Predicate>
class FilterClosure {
public:
    explicit FilterClosure(Predicate pred) : pred_(std::move(pred)) {}
    Predicate pred_;
};

template<typename Predicate>
auto Filter(Predicate&& pred) {
    return FilterClosure<std::decay_t<Predicate>>(std::forward<Predicate>(pred));
}

template<typename Range, typename Predicate>
class FilterAdapter {
public:
    FilterAdapter(Range range, Predicate pred) :
        range_(std::move(range)), pred_(std::move(pred)) {}

    auto begin() {
        return FilterIterator<decltype(range_.begin()), Predicate>
            (range_.begin(), range_.end(), &pred_);
    }

    auto end() {
        return FilterIterator<decltype(range_.begin()), Predicate>
            (range_.end(), range_.end(), &pred_);
    }
private:
    std::decay_t<Range> range_;
    Predicate pred_;
};

template<typename Range, typename Predicate>
auto operator|(Range&& range, FilterClosure<Predicate>&& clos) {
    return FilterAdapter<std::decay_t<Range>, Predicate>(
        std::forward<Range>(range), std::move(clos.pred_));
}