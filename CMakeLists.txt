cmake_minimum_required(VERSION 3.14)


project(Lab5_task8 LANGUAGES CXX)


set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


find_package(Threads REQUIRED)


add_executable(Lab5_task8 main.cpp)


target_link_libraries(Lab5_task8 PRIVATE Threads::Threads)