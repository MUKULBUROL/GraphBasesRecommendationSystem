# CMakeLists.txt - Build configuration for Graph Recommendation System
cmake_minimum_required(VERSION 3.12)
project(GraphRecommendationSystem VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler flags
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -O3)
endif()

# Main executable
add_executable(recommendation_demo main.cpp)

# Include directories
target_include_directories(recommendation_demo PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Installation rules
install(TARGETS recommendation_demo DESTINATION bin)

# Print build information
message(STATUS "")
message(STATUS "========================================")
message(STATUS "Graph-Based Recommendation System")
message(STATUS "========================================")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ compiler: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "C++ standard: C++${CMAKE_CXX_STANDARD}")
message(STATUS "====