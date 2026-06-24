#pragma once
#include <vector>
#include <unordered_map>
#include "FileInfo.h"
#include "ProgressTracker.h"

class DuplicateFinder {
public:
    std::unordered_map<std::string, std::vector<std::string>>
        findDuplicates(const std::vector<FileInfo>& files,
            ProgressTracker& tracker);
};