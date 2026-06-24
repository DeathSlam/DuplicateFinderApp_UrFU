#include <iostream>
#include <chrono>

#include "FileScanner.h"
#include "DuplicateFinder.h"
#include "CsvExporter.h"
#include "Logger.h"
#include "ProgressTracker.h"

int main() {
    std::ios::sync_with_stdio(false);

    std::string path;

    std::cout << "Введите директорию для поиска дубликатов: ";
    std::getline(std::cin, path);

    Logger logger("log.txt");
    logger.log("App started");

    FileScanner scanner;
    ProgressTracker tracker;

    std::cout << "\n[SCAN]\n";

    auto t1 = std::chrono::high_resolution_clock::now();

    auto files = scanner.scan(
        path,
        [&](const std::string& file, uintmax_t size) {
            tracker.update(file, size);
        }
    );

    auto t2 = std::chrono::high_resolution_clock::now();

    std::cout << "\nСканирование выполнено: " << files.size() << " файлов\n";

    logger.log("Scan finished");


    uintmax_t totalBytes = 0;
    for (auto& f : files)
        totalBytes += f.size;

    tracker.start(files.size(), totalBytes);

   
    std::cout << "\n[HASH]\n";

    DuplicateFinder finder;

    auto duplicates = finder.findDuplicates(files, tracker);

    CsvExporter exporter;
    exporter.exportToCsv(duplicates, "result.csv");

    logger.log("CSV exported");


    std::cout << "\n\n====================\n";
    std::cout << "Файлов: " << files.size() << "\n";
    std::cout << "Результат находится: result.csv\n";
    std::cout << "====================\n";

    logger.log("App finished");

    return 0;
}