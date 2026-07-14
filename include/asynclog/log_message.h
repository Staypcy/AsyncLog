#pragma once
#include<string>
#include"log_level.h"

namespace asynclog{
struct LogMessage{
    LogLevel level;
    std::string text;
};
}