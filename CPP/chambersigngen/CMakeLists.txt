cmake_minimum_required(VERSION 3.10.0)
project(chambersigngen VERSION 0.1.0 LANGUAGES C CXX)

add_executable(chambersigngen main.cpp
    smd_make.cpp
    configparser.cpp)

