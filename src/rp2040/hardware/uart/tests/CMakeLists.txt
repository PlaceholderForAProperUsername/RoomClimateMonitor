cmake_minimum_required(VERSION 3.31)
project(RP2040_UART_HostTests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(RP2040_UART_HostTests uart_test.cpp uart_compile.cpp)
target_include_directories(RP2040_UART_HostTests PRIVATE
        ../include
        ../../../reg_access/include
        ../../../system/resets/include
        ../../../../status/include
)

include(CTest)
if (BUILD_TESTING)
    add_test(NAME RP2040_UART_HostTests COMMAND RP2040_UART_HostTests)
endif ()