#include "asynclog/async_logger.h"
#include "asynclog/console_sink.h"
#include "asynclog/file_sink.h"
#include <memory>
#include <thread>
#include <vector>
#include <sstream>
#include <iostream>

int main() {
    asynclog::AsyncLogger logger;
    logger.addSink(std::make_shared<asynclog::ConsoleSink>());
    logger.addSink(std::make_shared<asynclog::FileSink>("stress_test.log"));

    const int NUM_THREADS = 4;
    const int MSGS_PER_THREAD = 100;

    std::cout << "启动 " << NUM_THREADS << " 个线程，"
              << "每个线程写 " << MSGS_PER_THREAD << " 条日志..." << std::endl;

    std::vector<std::thread> threads;
    for (int i = 0; i < NUM_THREADS; ++i) {
        threads.emplace_back([&logger, i, MSGS_PER_THREAD]() {
            for (int j = 0; j < MSGS_PER_THREAD; ++j) {
                std::ostringstream oss;
                oss << "线程#" << i << " 第" << j << "条日志";
                logger.info(oss.str());
            }
        });
    }

    // 等所有线程跑完
    for (auto& t : threads) {
        t.join();
    }

    std::cout << "所有线程已完成，共写入 "
              << NUM_THREADS * MSGS_PER_THREAD << " 条日志。" << std::endl;
    return 0;
}
