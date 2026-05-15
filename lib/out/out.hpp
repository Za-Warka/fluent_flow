#pragma once
#include <iostream>


class OutClosure {
public:
    OutClosure(std::ostream& stream);

    std::ostream& stream_;
};

OutClosure Out(std::ostream& stream);

template<typename Range>
void operator|(Range&& range, OutClosure&& clos) {
    for (auto&& elem : range) {
        clos.stream_ << elem;
    }
}