#include "asynclog/console_sink.h"
#include<iostream>

void asynclog::ConsoleSink::write(LogLevel level, const std::string message)
{
    const char* levelStr = "UNKNOWN";
    switch (level) {
        case LogLevel::INFO:  levelStr = "INFO";  break;
        case LogLevel::WARN:  levelStr = "WARN";  break;
        case LogLevel::ERROR: levelStr = "ERROR"; break;
    }
    std::cout << "[" << levelStr << "] " << message << std::endl;
}