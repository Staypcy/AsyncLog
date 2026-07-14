#pragma once

#include"log_level.h"
#include<string>

namespace asynclog{
class Sink{
public:
    virtual ~Sink()=default;
    virtual void write(LogLevel level,const std::string message)=0;
};
}