#pragma once 
#include "log_level.h"
#include "log_message.h"
#include "sink.h"
#include<atomic>
#include<condition_variable>
#include<memory>
#include<mutex>
#include<queue>
#include<thread>
#include<vector>

namespace asynclog{
class AsyncLogger{
public:
    AsyncLogger();
    ~AsyncLogger();

    void addSink(std::shared_ptr<Sink>sink);
    void log(LogLevel level,const std::string& message);
    void info(const std::string& message);
    void warn(const std::string& message);
    void error(const std::string& message);
private:
    void workerLoop();

    //sink
    std::vector<std::shared_ptr<Sink>>sinks_;

    //队列
    std::queue<LogMessage>queue_;
    std::mutex mutex_;
    std::condition_variable cv_;

    //线程管理
    std::thread worker_;
    std::atomic<bool>running_{true};
};
}