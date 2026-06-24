#include "DuplicateFinder.h"
#include "MD5Hasher.h"

std::unordered_map<std::string, std::vector<std::string>>
DuplicateFinder::findDuplicates(const std::vector<FileInfo>& files,
    ProgressTracker& tracker) {

    std::unordered_map<uintmax_t, std::vector<FileInfo>> bySize;

    uintmax_t totalBytes = 0;
    for (auto& f : files)
        bySize[f.size].push_back(f);

    MD5Hasher hasher;

    std::unordered_map<std::string, std::vector<std::string>> result;

    for (auto& [size, group] : bySize) {
        if (group.size() < 2) continue;

        for (auto& file : group) {

            auto md5 = hasher.hashFile(file.path,
                [&](uintmax_t processed, uintmax_t total) {
                    
                });

            result[md5].push_back(file.path);

            tracker.update(file.path, file.size);
        }
    }

    return result;
}