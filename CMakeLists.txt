cmake_minimum_required(VERSION 3.24) ## older cmake version had older clunkier fetch content feature...

project(EXCHANGE_ENGINE LANGUAGES CXX) ##by default cmake contains both c++ and c.. but here I am using only c++

include(FetchContent)

set(CMAKE_CXX_STANDARD  20)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
##During configuration if compiler doesn't support c++ 20 then we wanna fail loudly, not silently
##Otherwise cmake will siletnly fall back to c++ 17 and my project won't compile.. that version isn't suitable. 

set(CMAKE_CXX_EXTENSIONS OFF) ##Only use the standard c++ features, no compiler features needed.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(EXCHANGE_ENGINE INTERFACE)

target_include_directories(
    EXCHANGE_ENGINE
    INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)
target_compile_features(EXCHANGE_ENGINE INTERFACE cxx_std_20)

target_compile_options(
    EXCHANGE_ENGINE
    INTERFACE
    -Wall 
    -Wextra
    -Wpedantic
    -fno-exceptions
)

add_executable(
    engine
    src/engine_main.cpp
)

target_link_libraries(
    engine
    PRIVATE
        EXCHANGE_ENGINE
)

set_target_properties(
    engine
    PROPERTIES
        OUTPUT_NAME "engine"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/src"
)

add_executable(
    trader_terminal
    tools/trader_terminal.cpp
)
target_link_libraries(
    trader_terminal
    PRIVATE
        EXCHANGE_ENGINE
)
set_target_properties(
    trader_terminal
    PROPERTIES
        OUTPUT_NAME "trader_terminal"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tools"
)

add_executable(
    liquidity_bot
    tools/liquidity.cpp
)
target_link_libraries(
    liquidity_bot
    PRIVATE
        EXCHANGE_ENGINE
)
set_target_properties(
    liquidity_bot
    PROPERTIES
        OUTPUT_NAME "liquidity_bot"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tools"
)

