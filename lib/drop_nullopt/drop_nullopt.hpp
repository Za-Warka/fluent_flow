#pragma once
#include "iterator.hpp"

class DropNulloptClosure {};

inline DropNulloptClosure DropNullopt() {
    return DropNulloptClosure();
}

template<typename Range>
class DropNulloptAdapter {
public:
    DropNulloptAdapter(Range range) :
        range_(std::move(range)) {}
    
    auto begin() {
        return DropNulloptIterator<decltype(range_.begin())>
            (range_.begin(), range_.end());
    }

    auto end() {
        return DropNulloptIterator<decltype(range_.begin())>
            (range_.end(), range_.end());
    }
private:
    Range range_;
};

template<typename Range>
auto operator|(Range&& range, DropNulloptClosure&& clos) {
    return DropNulloptAdapter<std::decay_t<Range>>(
        std::forward<Range>(range));
}