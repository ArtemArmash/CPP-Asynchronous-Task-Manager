cmake_minimum_required(VERSION 3.10)

project(TaskMaster)

include_directories(Utils/include)

set(SOURCES
main.cpp
Utils/src/functions.cpp
)

add_executable(taskmaster ${SOURCES})

target_include_directories(taskmaster PRIVATE Utils/include)

find_package(Threads REQUIRED)
target_link_libraries(taskmaster PRIVATE Threads::Threads)