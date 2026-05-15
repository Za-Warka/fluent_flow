#include <string>
#include <filesystem>
#include "iterator.hpp"
#include "dir.hpp"

namespace fs = std::filesystem;

Dir::Dir(const std::string& path, bool recursive) :
    path_(path), recursive_(recursive) {}

DirIterator Dir::begin() const {
    return DirIterator(path_, recursive_);
}

DirIterator Dir::end() const {
    return DirIterator();
}