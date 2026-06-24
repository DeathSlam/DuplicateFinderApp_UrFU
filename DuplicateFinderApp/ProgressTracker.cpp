#include "ProgressTracker.h"
#include <iostream>

void ProgressTracker::start(size_t tf, uintmax_t tb) {
    totalFiles = tf;
    totalBytes = tb;
    processedFiles = 0;
    processedBytes = 0;

    startTime = std::chrono::steady_clock::now();
    lastRender = startTime;
}

void ProgressTracker::update(const std::string& file, uintmax_t size) {
    currentFile = file;
    processedFiles++;
    processedBytes += size;

    render();
}

void ProgressTracker::render() {
    auto now = std::chrono::steady_clock::now();

    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastRender).count();
    if (ms < 100) return;

    lastRender = now;

    if (totalFiles == 0) return;

    double percent = (double)processedFiles / (double)totalFiles;

    int width = 30;
    int pos = (int)(percent * width);

    std::cout << "\r[";

    for (int i = 0; i < width; i++)
        std::cout << (i < pos ? "█" : "░");

    std::cout << "] "
        << (int)(percent * 100) << "% "
        << processedFiles << "/" << totalFiles
        << " | " << speedMBps() << " MB/s"
        << " | " << currentFile.substr(currentFile.find_last_of("\\") + 1)
        << "        ";

    std::cout.flush();
}

double ProgressTracker::speedMBps() const {
    auto now = std::chrono::steady_clock::now();
    double sec = std::chrono::duration<double>(now - startTime).count();

    if (sec <= 0.0001) return 0.0;

    return (processedBytes / 1024.0 / 1024.0) / sec;
}