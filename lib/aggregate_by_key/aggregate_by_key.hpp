#pragma once
#include <unordered_map> 
#include <vector>
#include <utility>


template<typename Seed, typename Aggregator, typename Selector>
class AggregateByKeyClosure {
public:
    AggregateByKeyClosure(Seed seed, Aggregator aggregator, Selector selector) :
        seed_(seed), aggregator_(aggregator), selector_(selector) {}

    Seed seed_;
    Aggregator aggregator_;
    Selector selector_;
};

template<typename Seed, typename Aggregator, typename Selector>
auto AggregateByKey(Seed&& seed, Aggregator&& aggregator, Selector&& selector) {
    return AggregateByKeyClosure<std::decay_t<Seed>, std::decay_t<Aggregator>, std::decay_t<Selector>>(
        std::forward<Seed>(seed),
        std::forward<Aggregator>(aggregator),
        std::forward<Selector>(selector)
    );
}

template<typename Range, typename Seed, typename Aggregator, typename Selector>
auto operator|(Range&& range, AggregateByKeyClosure<Seed, Aggregator, Selector>&& aggr) {
    using Key = std::decay_t<decltype(aggr.selector_(*range.begin()))>;
    std::vector<std::pair<Key, Seed>> res;
    std::unordered_map<Key, size_t> index_map;
    for (auto&& elem : range) {
        auto key = aggr.selector_(elem);
        auto it = index_map.find(key);
        if (it == index_map.end()) {
            index_map[key] = res.size();
            res.emplace_back(key, aggr.seed_);
        }
        aggr.aggregator_(elem, res[index_map[key]].second);
    }
    return res;
}