
cmake_minimum_required(VERSION 3.20)

project(Bebot_Testing_Platform LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)


add_executable(Bebot_Testing_Platform Src/main.cpp
        Src/GUI/LoadEnvirnoment.cpp
        Src/GUI/LoadEnvirnoment.h
)

target_link_libraries(Bebot_Testing_Platform PRIVATE raylib)
