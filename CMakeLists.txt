cmake_minimum_required(VERSION 3.10)

project(crypt_decrypt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(PROJECT_SOURCES
    main.cpp
    cryptmanager.h
    cryptmanager.cpp
)

add_executable(crypt_decrypt ${PROJECT_SOURCES})

