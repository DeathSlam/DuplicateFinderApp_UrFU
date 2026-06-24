#include "CsvExporter.h"
#include <fstream>

void CsvExporter::exportToCsv(
    const std::unordered_map<std::string, std::vector<std::string>>& data,
    const std::string& filename)
{
    std::ofstream out(filename, std::ios::binary);

    
    unsigned char bom[] = { 0xEF, 0xBB, 0xBF };
    out.write(reinterpret_cast<char*>(bom), 3);

    out << "md5,file_path,group_id\n";

    int groupId = 0;

    for (const auto& [hash, files] : data) {

        for (const auto& file : files) {
            out << hash << ",\"" << file << "\"," << groupId << "\n";
        }

        groupId++;
    }

    out.close();
}