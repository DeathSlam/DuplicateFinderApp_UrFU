#include "MD5Hasher.h"
#include "MD5.h"
#include <Windows.h>

std::string MD5Hasher::hashFile(const std::string& path, ProgressCallback cb) {
    HANDLE file = CreateFileA(
        path.c_str(),
        GENERIC_READ,
        FILE_SHARE_READ,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );

    if (file == INVALID_HANDLE_VALUE)
        return "";

    const DWORD BUF_SIZE = 256 * 1024; 
    unsigned char buffer[BUF_SIZE];
    DWORD read = 0;

    LARGE_INTEGER fileSize;
    GetFileSizeEx(file, &fileSize);

    uintmax_t total = fileSize.QuadPart;
    uintmax_t processed = 0;

    MD5 md5;

    while (ReadFile(file, buffer, BUF_SIZE, &read, NULL) && read > 0) {
        md5.update(buffer, read);
        processed += read;

        if (cb)
            cb(processed, total);
    }

    CloseHandle(file);

    md5.finalize();
    return md5.hexdigest();
}