#pragma once
#include <string>
#include <fstream>
#include <mutex>

class Logger {
public:
    Logger(const std::string& file);
    ~Logger();

    void log(const std::string& msg);

private:
    std::ofstream m_out;
    std::mutex m_mutex;
};