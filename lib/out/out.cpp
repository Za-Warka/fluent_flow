#include <iostream>
#include "out.hpp"

OutClosure::OutClosure(std::ostream& stream) : 
    stream_(stream) {}

OutClosure Out(std::ostream& stream) {
    return OutClosure(stream);
}