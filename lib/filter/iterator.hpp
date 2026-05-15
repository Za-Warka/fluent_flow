#pragma once


template<typename IteratorBase, typename Predicate>
class FilterIterator {
public:
    FilterIterator(IteratorBase base_it, IteratorBase end_it, Predicate* pred) :
        base_it_(std::move(base_it)), end_it_(std::move(end_it)), pred_(pred) {
        
        FindNext();
    }
    
    FilterIterator& operator++() {
        ++base_it_;
        FindNext();
        return *this;
    }

    decltype(auto) operator*() const {
        return *base_it_;
    }

    bool operator==(const FilterIterator& other) const {
        return base_it_ == other.base_it_; 
    }

    bool operator!=(const FilterIterator& other) const {
        return !(*this == other);
    }
private:
    void FindNext() {
        while (base_it_ != end_it_ && !(*pred_)(*base_it_)) {
            ++base_it_;
        }
    }
    
    IteratorBase base_it_;
    IteratorBase end_it_;
    Predicate* pred_;
};