#pragma once
#include <string>
#include <variant>
#include <filesystem>


namespace fs = std::filesystem;

class DirIterator {
public:
    DirIterator();

    DirIterator(const fs::path& path, bool recursive);

    const fs::path& operator*() const;

    DirIterator& operator++();

    bool operator==(const DirIterator& other) const;

    bool operator!=(const DirIterator& other) const;
private:
    bool IsEnd() const;

    void UpdateCurrentFile();

    fs::path current_file_;
    std::variant<fs::directory_iterator, fs::recursive_directory_iterator> fs_it_;
};