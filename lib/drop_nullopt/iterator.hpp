#pragma once


template<typename IteratorBase>
class DropNulloptIterator {
public:
    DropNulloptIterator(IteratorBase base_it, IteratorBase end_it) :
        base_it_(base_it), end_it_(end_it) {
        
        FindNext();
    }

    DropNulloptIterator& operator++() {
        ++base_it_;
        FindNext();
        return *this;
    }

    decltype(auto) operator*() const {
        return *(*base_it_);
    }

    bool operator==(const DropNulloptIterator& other) const {
        return base_it_ == other.base_it_;
    }

    bool operator!=(const DropNulloptIterator& other) const {
        return !(*this == other);
    } 
private:
    void FindNext() {
        while (base_it_ != end_it_ && !(*base_it_)) {
            ++base_it_;
        }
    }

    IteratorBase base_it_;
    IteratorBase end_it_;
};