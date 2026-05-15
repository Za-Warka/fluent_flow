#pragma once


template<typename IteratorBase, typename Func>
class TransformIterator {
public:
    TransformIterator(IteratorBase&& base_it, Func* func) : 
        base_it_(std::move(base_it)), func_(func) {}
    
    TransformIterator& operator++() {
        ++base_it_;
        return *this;
    }

    decltype(auto) operator*() const {
        return (*func_)(*base_it_);
    }

    bool operator==(const TransformIterator& other) const {
        return base_it_ == other.base_it_;
    }

    bool operator!=(const TransformIterator& other) const {
        return !(*this == other);
    }
private:
    IteratorBase base_it_;
    Func* func_;
};
