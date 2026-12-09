cmake_minimum_required(VERSION 3.16)
project(motosync_host_tests LANGUAGES CXX)

enable_testing()

add_executable(signal_test unit/signal_test.cpp)
target_include_directories(signal_test PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/..")
set_target_properties(signal_test PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)

add_test(NAME signal_test COMMAND signal_test)
