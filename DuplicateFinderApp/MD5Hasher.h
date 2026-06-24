#pragma once
#include <string>
#include <functional>

class MD5Hasher {
public:
    using ProgressCallback = std::function<void(uintmax_t processed, uintmax_t total)>;

    std::string hashFile(const std::string& path, ProgressCallback cb = nullptr);
};