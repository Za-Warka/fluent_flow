#pragma once
#include <string>
#include "iterator.hpp"


class SplitClosure {
public:
    SplitClosure(const std::string& delimeters);
    
    std::string delimeters_;
};

SplitClosure Split(const std::string& delimeters);

template<typename Range>
class SplitAdapter {
public:
    SplitAdapter(Range range, const std::string& delimeters) :
        range_(std::move(range)), delimeters_(delimeters) {}
    
    auto begin() {
        return SplitIterator<decltype(range_.begin())>
            (range_.begin(), range_.end(), delimeters_);
    }

    auto end() {
        return SplitIterator<decltype(range_.begin())>
            (range_.end(), range_.end(), delimeters_);
    }
private:
    std::decay_t<Range> range_;
    std::string delimeters_;
};

template<typename Range>
auto operator|(Range&& range, SplitClosure&& clos) {
    return SplitAdapter<std::decay_t<Range>> (
        std::forward<Range>(range), std::move(clos.delimeters_));
}