#pragma once
#include <string>
#include <iterator>


template<typename IteratorBase>
class SplitIterator {
public:
    SplitIterator(IteratorBase base_it, IteratorBase end_it, const std::string& delimeters) :
         base_it_(std::move(base_it)), end_it_(std::move(end_it)), delimeters_(delimeters), is_end_(false), index_(0) {

        if (base_it_ == end_it_) {
            is_end_ = true;
            return;
        }
        ReadCurrentStream();
        FindNext();
    }

    SplitIterator& operator++() {
        FindNext();
        return *this;
    }

    const std::string& operator*() const {
        return word_;
    }

    bool operator==(const SplitIterator& other) const {
        if (is_end_ && other.is_end_) {
            return true;
        }
        if (is_end_ || other.is_end_) {
            return false;
        }
        return base_it_ == other.base_it_ && index_ == other.index_;
    }

    bool operator!=(const SplitIterator& other) const {
        return !(*this == other);
    }

private:
    void ReadCurrentStream() {
        sentence_ = std::string(
            std::istreambuf_iterator<char>(*base_it_),
            std::istreambuf_iterator<char>()
        );
        index_ = 0;
    }

    void FindNext() {
        while (true) {
            if (index_ > sentence_.size()) {
                ++base_it_;
                if (base_it_ == end_it_) {
                    is_end_ = true;
                    return;
                }
                ReadCurrentStream();
                continue;
            }

            size_t end = sentence_.find_first_of(delimeters_, index_);

            if (end == std::string::npos) {
                word_ = sentence_.substr(index_);
                index_ = sentence_.size() + 1;
            } else {
                word_ = sentence_.substr(index_, end - index_);
                index_ = end + 1;
            }
            return;
        }
    }

    std::string delimeters_;
    std::string sentence_;
    std::string word_;
    size_t index_;
    bool is_end_;

    IteratorBase base_it_;
    IteratorBase end_it_;
};