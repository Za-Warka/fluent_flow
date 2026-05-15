#pragma once
#include <fstream>
#include <string>
#include "iterator.hpp"


class OpenFilesClosure {};

inline OpenFilesClosure OpenFiles() {
    return OpenFilesClosure();
};

template<typename Range>
class OpenFilesAdapter {
public:
    OpenFilesAdapter(Range range) : range_(std::move(range)) {}

    auto begin() {
        return OpenFilesIterator<decltype(range_.begin())>
            (range_.begin(), range_.end());
    }

    auto end() {
        return OpenFilesIterator<decltype(range_.begin())>
            (range_.end(), range_.end());
    }
private:
    std::decay_t<Range> range_;
};

template<typename Range>
auto operator|(Range&& range, OpenFilesClosure&& clos) {
    return OpenFilesAdapter<std::decay_t<Range>> (
        std::forward<Range>(range));
}