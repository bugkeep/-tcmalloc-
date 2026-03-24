cmake_minimum_required(VERSION 4.0)
project(memory_pool_improvement)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(memory_pool_improvement
        main.cpp
        ThreadCache.cpp
        CentralCache.cpp
        PageCache.cpp
)
