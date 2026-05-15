#pragma once
#include <vector>

class AsVectorClosure {};

AsVectorClosure AsVector();

template<typename Range>
auto operator|(Range&& range, AsVectorClosure&& clos) {
    using T = std::decay_t<decltype(*range.begin())>;
    std::vector<T> res;
    for (auto&& elem : range) {
        res.push_back(std::move(elem));
    }
    return res;
}