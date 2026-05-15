#pragma once
#include "iterator.hpp"
#include <utility>


template<typename Func>
class TransformClosure {
public:
    explicit TransformClosure(Func func) : func_(std::move(func)) {}
    Func func_;
};

template<typename Func>
auto Transform(Func&& func) {
    return TransformClosure<std::decay_t<Func>>(std::forward<Func>(func));
}

template<typename Range, typename Func>
class TransformAdapter {
public:
    TransformAdapter(Range range, Func func) :
        range_(std::move(range)), func_(std::move(func)) {}

    auto begin() {
        return TransformIterator<decltype(range_.begin()), Func>
            (std::move(range_.begin()), &func_);
    }

    auto end() {
        return TransformIterator<decltype(range_.begin()), Func>
            (std::move(range_.end()), &func_);
    }
private:
    std::decay_t<Range> range_;
    Func func_;
};


template<typename Range, typename Func>
auto operator|(Range&& range, TransformClosure<Func>&& clos) {
    return TransformAdapter<std::decay_t<Range>, Func>(
        std::forward<Range>(range), std::move(clos.func_));
}