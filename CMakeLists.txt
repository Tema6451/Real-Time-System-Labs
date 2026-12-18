cmake_minimum_required(VERSION 3.25)
project(RealTimeSystemLabs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)   

if(MSVC)
    add_compile_options(/utf-8)
endif()

# --- Lab 1 ---
add_executable(lab1_task1 Lab1/Task1/main.cpp)
add_executable(lab1_task2 Lab1/Task2/main.cpp)
add_executable(lab1_task3 Lab1/Task3/main.cpp)

# --- Lab 2 ---
add_executable(lab2 Lab2/main.cpp)

# --- Lab 3 ---
add_executable(lab3 Lab3/main.cpp)

# --- Lab 4 ---
add_executable(lab4 Lab4/main.cpp)

# --- Lab 5 ---
add_executable(lab5 Lab5/main.cpp)

# --- Lab 6 ---
add_executable(lab6_task1 Lab6/Task1/main.cpp)
add_executable(lab6_task2 Lab6/Task2/main.cpp)

set_target_properties(lab6_task1 lab6_task2 PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
)

add_executable(lab7_udp_server Lab7/UDPServer/main.cpp)
add_executable(lab7_udp_client Lab7/UDPClient/main.cpp)
add_executable(lab7_tcp_server Lab7/TCPServer/main.cpp)
add_executable(lab7_tcp_client Lab7/TCPClient/main.cpp)