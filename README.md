# AsyncLog — C++ 异步日志系统

基于 **生产者-消费者模型** 的跨平台异步日志库，支持多线程并发写入、多输出目标。

## 架构

```
多业务线程（生产者）              后台线程（消费者）
┌──────────┐  ┌──────────┐      ┌─────────────────────────┐
│  线程 A   │  │  线程 B   │      │      workerLoop()       │
│ log.info  │  │log.error │      │                         │
└────┬─────┘  └────┬─────┘      │  从队列批量取出日志       │
     │              │            │       │                 │
     └──────┬───────┘            │       ▼                 │
            ▼                    │  ┌─────────────────┐   │
   ┌────────────────┐            │  │ ConsoleSink      │   │
   │  LockedQueue   │────────────│──▶  → stdout        │   │
   │  + mutex       │            │  ├─────────────────┤   │
   │  + cond_var    │            │  │ FileSink          │   │
   └────────────────┘            │  │  → app.log        │   │
                                 │  └─────────────────┘   │
                                 └─────────────────────────┘
```

## 特性

- [x] 支持 `INFO` / `WARN` / `ERROR` 三级日志
- [x] 支持输出到控制台
- [x] 支持输出到文件（追加模式）
- [x] 支持多线程并发写日志
- [x] 使用队列缓存日志，后台线程异步落盘
- [x] CMake 构建，跨平台支持
- [x] 通过 RAII 管理资源生命周期

## 目录结构

```
AsyncLog/
├── CMakeLists.txt
├── README.md
├── include/
│   └── asynclog/
│       ├── log_level.h        # 日志级别枚举
│       ├── log_message.h      # 日志消息结构体
│       ├── sink.h             # Sink 抽象基类（纯虚接口）
│       ├── console_sink.h     # 控制台输出
│       ├── file_sink.h        # 文件输出
│       ├── logger.h           # 同步日志器
│       └── async_logger.h     # 异步日志器（核心）
└── src/
    ├── main.cpp               # 多线程压测示例
    ├── logger.cpp
    ├── async_logger.cpp
    ├── console_sink.cpp
    └── file_sink.cpp
```

## 构建与运行

```bash
# 1. 克隆项目
cd AsyncLog

# 2. 构建
mkdir build && cd build
cmake ..
cmake --build .

# 3. 运行
./AsyncLog
```

## 使用示例

```cpp
#include "asynclog/async_logger.h"
#include "asynclog/console_sink.h"
#include "asynclog/file_sink.h"

int main() {
    asynclog::AsyncLogger logger;

    // 添加输出目标
    logger.addSink(std::make_shared<asynclog::ConsoleSink>());
    logger.addSink(std::make_shared<asynclog::FileSink>("app.log"));

    // 写日志（多线程安全）
    logger.info("服务启动成功");
    logger.warn("磁盘使用率超过 80%");
    logger.error("数据库连接超时");

    return 0;  // 析构时自动 flush 所有日志
}
```

## 技术栈

`C++17` `CMake` `RAII` `多线程` `std::mutex` `std::condition_variable` `std::atomic` `智能指针` `虚函数/多态` `生产者-消费者模型`

## 核心设计

### 1. Sink 接口 — 策略模式

将所有输出目标抽象为 `Sink` 纯虚基类，`ConsoleSink` 和 `FileSink` 分别实现 `write()`。Logger 只持有 `std::vector<std::shared_ptr<Sink>>`，通过虚函数多态调用，扩展新输出目标不需要改动 Logger 代码。

### 2. 异步落盘 — 生产者-消费者

- **业务线程**（生产者）调用 `log()` 时，仅将消息推入队列并通知后台线程，立即返回，不阻塞业务逻辑。
- **后台线程**（消费者）通过 `std::condition_variable` 阻塞等待，被唤醒后批量取出队列中的所有消息，统一写入各个 Sink。

### 3. RAII 生命周期管理

| 资源 | 管理方式 |
|------|---------|
| 后台线程 | 构造时 `std::thread` 启动，析构时 `join()` 等待退出 |
| 文件句柄 | `std::ofstream` 成员变量，随 `FileSink` 析构自动关闭 |
| 堆内存 | `std::shared_ptr` 自动引用计数，无手动 `delete` |
| 队列残留 | 析构时 flush 剩余日志，保证不丢失 |

### 4. 线程安全

- `std::mutex` 保护日志队列的并发读写
- `std::atomic<bool>` 控制后台线程退出信号，避免数据竞争
- `std::lock_guard` / `std::unique_lock` 保证锁在异常时也能正确释放

## 后续扩展方向

- [ ] 支持更多日志级别（TRACE、DEBUG、FATAL）
- [ ] 自定义日志格式（时间戳格式、线程 ID、文件名行号）
- [ ] 文件滚动（按大小/按时间切割）
- [ ] 异步日志性能 benchmark（吞吐量对比同步版本）
- [ ] 双缓冲区（减少锁竞争，进一步提升性能）
