#include <string>
#include <variant>
#include <filesystem>
#include "iterator.hpp"

namespace fs = std::filesystem;

DirIterator::DirIterator() = default;

DirIterator::DirIterator(const fs::path& path, bool recursive) {
    if (recursive) {
        fs_it_ = fs::recursive_directory_iterator(path);
    } else {
        fs_it_ = fs::directory_iterator(path);
    }
    UpdateCurrentFile();
}

const fs::path& DirIterator::operator*() const {
    return current_file_;
}

DirIterator& DirIterator::operator++() {
    std::visit([](auto&& arg) {
        ++arg;
    }, fs_it_);
    
    UpdateCurrentFile();
    return *this;
}

void DirIterator::UpdateCurrentFile() {
    std::visit([this](auto&& arg) {
        if (arg != std::remove_reference_t<decltype(arg)>{}) {
            this->current_file_ = arg->path();
        } else {
            this->current_file_ = "";
        }
    }, fs_it_);
}

bool DirIterator::IsEnd() const {
    return std::visit([](auto&& arg) {
        return arg == std::remove_reference_t<decltype(arg)>{};
    }, fs_it_);
}

bool DirIterator::operator==(const DirIterator& other) const {
    if (IsEnd() && other.IsEnd()) {
        return true;
    } else if (IsEnd() || other.IsEnd()) {
        return false;
    } else {
        return std::visit([this, &other](auto&& arg) {
            return this->current_file_ == other.current_file_;
        }, fs_it_);
    }
}

bool DirIterator::operator!=(const DirIterator& other) const {
    return !(*this == other);
}