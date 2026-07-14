#pragma once

#include"sink.h"

namespace asynclog{
class ConsoleSink:public Sink{
public:
    void write(LogLevel level,const std::string message)override;
};
}