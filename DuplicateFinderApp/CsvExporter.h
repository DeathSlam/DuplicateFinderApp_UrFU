#pragma once
#include <unordered_map>
#include <vector>
#include <string>

class CsvExporter {
public:
    void exportToCsv(
        const std::unordered_map<std::string, std::vector<std::string>>& data,
        const std::string& path
    );
};