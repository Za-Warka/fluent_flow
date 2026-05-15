#include <iostream>
#include <string>
#include "write.hpp"

WriteClosure::WriteClosure(std::ostream& stream, const std::string& delimeter) :
    stream_(stream), delimeter_(delimeter) {}

WriteClosure Write(std::ostream& stream, const std::string& delimeter) {
    return WriteClosure(stream, delimeter);
}

WriteClosure Write(std::ostream& stream, char delimeter) {
    return WriteClosure(stream, std::string(1, delimeter));
}