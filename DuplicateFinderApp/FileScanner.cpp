#include "FileScanner.h"
#include <filesystem>

namespace fs = std::filesystem;

std::vector<FileInfo> FileScanner::scan(const std::string& root, Callback cb) {
    std::vector<FileInfo> files;

    std::error_code ec;

    fs::recursive_directory_iterator it(
        root,
        fs::directory_options::skip_permission_denied,
        ec
    );

    fs::recursive_directory_iterator end;

    for (; it != end; it.increment(ec)) {

        if (ec) {
            ec.clear();
            continue;
        }

        try {
            if (fs::is_regular_file(it->path())) {

                uintmax_t size = fs::file_size(it->path(), ec);

                files.push_back({ it->path().string(), size });

                if (cb)
                    cb(it->path().string(), size);
            }
        }
        catch (...) {}
    }

    return files;
}