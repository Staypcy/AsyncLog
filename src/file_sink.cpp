#include "asynclog/file_sink.h"
#include<chrono>
#include<ctime>
#include<iomanip>

asynclog::FileSink::FileSink(const std::string &filepath)
{
    file_.open(filepath, std::ios::app);  // append 模式，不覆盖旧日志
    if (!file_.is_open()) {
        throw std::runtime_error("Failed to open log file: " + filepath);
    }
}

void asynclog::FileSink::write(LogLevel level, const std::string message)
{
    const char* levelStr = "UNKNOWN";
    switch (level) {
        case LogLevel::INFO:  levelStr = "INFO";  break;
        case LogLevel::WARN:  levelStr = "WARN";  break;
        case LogLevel::ERROR: levelStr = "ERROR"; break;
    }

    auto now=std::chrono::system_clock::now();
    auto time=std::chrono::system_clock::to_time_t(now);
    file_ << "[" << levelStr << "] "
          << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S")
          << " " << message << std::endl;
}
