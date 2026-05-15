#pragma once
#include <fstream>

template<typename IteratorBase>
class OpenFilesIterator {
public:
    OpenFilesIterator(const OpenFilesIterator&) = delete;
    OpenFilesIterator& operator=(const OpenFilesIterator&) = delete;

    OpenFilesIterator(OpenFilesIterator&&) = default;
    OpenFilesIterator& operator=(OpenFilesIterator&&) = default;

    OpenFilesIterator(IteratorBase base_it, IteratorBase end_it) : 
        base_it_(base_it), end_it_(end_it) {
        
        if (base_it_ != end_it_) {
            current_.open(*base_it_);
        }
    }

    OpenFilesIterator& operator++() {
        ++base_it_;
        if (base_it_ != end_it_) {
            current_.close();
            current_.open(*base_it_);
        }
        return *this;
    }

    std::ifstream& operator*() {
        return current_;
    }

    bool operator==(const OpenFilesIterator& other) const {
        return base_it_ == other.base_it_;
    }

    bool operator!=(const OpenFilesIterator& other) const {
        return !(*this == other);
    }
private:
    IteratorBase base_it_;
    IteratorBase end_it_;
    std::ifstream current_;
};