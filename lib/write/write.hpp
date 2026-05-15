#pragma once
#include <iostream>
#include <string>

class WriteClosure {
public:
    WriteClosure(std::ostream& stream, const std::string& delimeter);

    std::ostream& stream_;
    std::string delimeter_;
};

WriteClosure Write(std::ostream& stream, const std::string& delimeter);

WriteClosure Write(std::ostream& stream, char delimeter);

template<typename Range>
void operator|(Range&& range, WriteClosure&& clos) {
    for (auto&& elem : range) {
        clos.stream_ << elem << clos.delimeter_;
    }
}