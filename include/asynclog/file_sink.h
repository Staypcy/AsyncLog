#pragma once

#include"sink.h"
#include<fstream>
#include<string>

namespace asynclog{
class FileSink:public Sink{
public:
    explicit FileSink(const std::string& filepath);
    ~FileSink()override=default;

    void write(LogLevel level,const std::string message)override;
private:
    std::ofstream file_;
};
}