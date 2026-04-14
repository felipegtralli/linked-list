# Minimum CMake version
cmake_minimum_required(VERSION 3.10)

# Project name and language
project(linked_list)

# Include directory for headers
include_directories(include)

# Add the library target (static library)
add_library(linked_list STATIC src/linked_list.c)

# Optionally, set the output directory for libraries
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Add test executable and link to the library
add_executable(test_linked_list src/test_linked_list.c)
target_link_libraries(test_linked_list PRIVATE linked_list)
