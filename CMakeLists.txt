cmake_minimum_required(VERSION 4.1)

project(SIW LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(
    SIW_app
    app/main.cpp
)