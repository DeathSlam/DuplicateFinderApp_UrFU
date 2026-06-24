#pragma once
#include <vector>
#include <string>
#include <functional>
#include "FileInfo.h"

class FileScanner {
public:
    using Callback = std::function<void(const std::string&, uintmax_t)>;

    std::vector<FileInfo> scan(const std::string& root, Callback cb = nullptr);
};