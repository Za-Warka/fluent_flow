#include <string>
#include "split.hpp"

SplitClosure::SplitClosure(const std::string& delimeters) : 
    delimeters_(delimeters) {}

SplitClosure Split(const std::string& delimeters) {
    return SplitClosure(delimeters);
}