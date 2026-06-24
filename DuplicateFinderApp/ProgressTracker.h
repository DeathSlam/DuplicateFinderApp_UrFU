#pragma once
#include <string>
#include <chrono>

class ProgressTracker {
public:
    void start(size_t totalFiles, uintmax_t totalBytes);
    void update(const std::string& file, uintmax_t size);
    void render();
    double speedMBps() const;

private:
    size_t totalFiles = 0;
    size_t processedFiles = 0;

    uintmax_t totalBytes = 0;
    uintmax_t processedBytes = 0;

    std::string currentFile;

    std::chrono::steady_clock::time_point startTime;
    std::chrono::steady_clock::time_point lastRender;
};