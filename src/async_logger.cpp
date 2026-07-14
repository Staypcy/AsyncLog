#include "asynclog/async_logger.h"

asynclog::AsyncLogger::AsyncLogger()
{
    worker_=std::thread(&AsyncLogger::workerLoop,this);
}

asynclog::AsyncLogger::~AsyncLogger()
{
    running_.store(false);
    cv_.notify_one();
    if(worker_.joinable()){
        worker_.join();
    }
}

void asynclog::AsyncLogger::addSink(std::shared_ptr<Sink> sink)
{
    sinks_.push_back(std::move(sink));
}

void asynclog::AsyncLogger::log(LogLevel level, const std::string &message)
{
    {
        std::lock_guard<std::mutex>lock(mutex_);
        queue_.push({level,message});
    }
    cv_.notify_one();
}

void asynclog::AsyncLogger::info(const std::string& message)  { log(LogLevel::INFO, message); }
void asynclog::AsyncLogger::warn(const std::string& message)  { log(LogLevel::WARN, message); }
void asynclog::AsyncLogger::error(const std::string& message) { log(LogLevel::ERROR, message); }


void asynclog::AsyncLogger::workerLoop()
{
    while(running_.load())
    {
        std::unique_lock<std::mutex>lock(mutex_);

        cv_.wait(lock,[this](){
            return !queue_.empty()||!running_.load();
        });

        auto messages=std::move(queue_);
        lock.unlock();                               // 立刻解锁

        while (!messages.empty()) {
            auto& msg = messages.front();
            for (auto& sink : sinks_) {
                sink->write(msg.level, msg.text);    // 多态调用
            }
            messages.pop();
        }
    }

    std::unique_lock<std::mutex>lock(mutex_);
    auto remaining=std::move(queue_);
    lock.unlock();
    while (!remaining.empty()) {
        auto& msg = remaining.front();
        for (auto& sink : sinks_) {
            sink->write(msg.level, msg.text);
        }
        remaining.pop();
    }
}
