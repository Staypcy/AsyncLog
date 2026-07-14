#include "asynclog\logger.h"
#include <iostream>

namespace asynclog {
void Logger::addSink(std::shared_ptr<Sink> sink){
    sinks_.push_back(std::move(sink));
}

//统一调用接口
void Logger::log(LogLevel level, const std::string& message) {
    for(auto& sink:sinks_){
        sink->write(level,message);
    }
}

void Logger::info(const std::string& message)  { log(LogLevel::INFO, message); }
void Logger::warn(const std::string& message)  { log(LogLevel::WARN, message); }
void Logger::error(const std::string& message) { log(LogLevel::ERROR, message); }

}  // namespace asynclog
