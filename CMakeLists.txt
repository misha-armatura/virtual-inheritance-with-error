cmake_minimum_required(VERSION 3.10)
project(VirtualInheritanceTest)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Create library with USE_DEBUG
add_library(LibWithDebug SHARED Lib.cpp)
target_compile_definitions(LibWithDebug PRIVATE USE_DEBUG)
set_target_properties(LibWithDebug PROPERTIES 
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
    OUTPUT_NAME "libwithdebug")

# Create library without USE_DEBUG
add_library(LibWithoutDebug SHARED Lib.cpp)
set_target_properties(LibWithoutDebug PROPERTIES 
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
    OUTPUT_NAME "libwithoutdebug")

# Create executable
add_executable(VirtualTest main.cpp)

# Specify path to libraries
target_link_directories(VirtualTest PRIVATE "${CMAKE_BINARY_DIR}/lib")
target_link_libraries(VirtualTest libwithdebug libwithoutdebug)

# We need USE_DEBUG in main.cpp to see the getDebugInfo declaration
target_compile_definitions(VirtualTest PRIVATE USE_DEBUG)

