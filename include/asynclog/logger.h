#pragma once
#include"log_level.h"
#include<string>
#include"asynclog/sink.h"
#include<memory>
#include<vector>

namespace asynclog{
class Logger{
public:
    void addSink(std::shared_ptr<Sink> sink);
    void log(LogLevel level,const std::string& message);
    void info(const std::string& message);
    void warn(const std::string& message);
    void error(const std::string&message);
private:
    std::vector<std::shared_ptr<Sink>>sinks_;
};
}