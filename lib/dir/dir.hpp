#pragma once
#include <string>
#include <filesystem>
#include "iterator.hpp"


class Dir {
public:
    Dir(const std::string& path, bool recursive = false);
    
    DirIterator begin() const;

    DirIterator end() const;

private:
    std::string path_;
    bool recursive_;
};