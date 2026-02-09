cmake_minimum_required(VERSION 3.10)

project(CNG213_Assignment2 C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(
    CNG213_Assignment2
    flightsApp.c
    avltree.c
)

target_include_directories(
    CNG213_Assignment2
    PRIVATE
    .
)