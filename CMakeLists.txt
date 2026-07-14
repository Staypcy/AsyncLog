cmake_minimum_required(VERSION 3.12)
project(AsyncLog)

set(CMAKE_CXX_STANDARD 17)

add_executable(AsyncLog
    src/main.cpp
    src/logger.cpp
    src/file_sink.cpp
    src/console_sink.cpp
    src/async_logger.cpp
)

target_include_directories(AsyncLog PRIVATE 
    include
)