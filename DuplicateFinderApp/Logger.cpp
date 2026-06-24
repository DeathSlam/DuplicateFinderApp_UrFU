#include "Logger.h"
#include <chrono>
#include <ctime>

Logger::Logger(const std::string& file) {
    m_out.open(file, std::ios::app);
}

Logger::~Logger() {
    if (m_out.is_open())
        m_out.close();
}

void Logger::log(const std::string& msg) {
    std::lock_guard<std::mutex> lock(m_mutex);

    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);

    char buffer[26];
    ctime_s(buffer, sizeof(buffer), &t); 

    
    buffer[strcspn(buffer, "\n")] = 0;

    m_out << buffer << " : " << msg << "\n";
}