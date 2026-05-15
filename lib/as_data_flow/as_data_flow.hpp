#pragma once

template<typename IteratorBase>
class AsDataFlowAdapter {
public:
    using value_type = std::decay_t<decltype
        (*std::declval<IteratorBase>())>;

    AsDataFlowAdapter(IteratorBase begin, IteratorBase end) : 
        begin_(begin), end_(end) {}

    auto begin() const {
        return begin_;
    }
    auto end() const {
        return end_;
    }
private:
    IteratorBase begin_;
    IteratorBase end_;
};

template<typename Container>
auto AsDataFlow(Container& container) {
    return AsDataFlowAdapter(container.begin(), container.end());
}