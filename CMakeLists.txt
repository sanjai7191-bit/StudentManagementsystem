cmake_minimum_required(VERSION 3.14)
project(StudentManagementSystem VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files
set(SOURCES
    src/main.cpp
    src/Student.cpp
    src/FileHandler.cpp
    src/StudentManager.cpp
    src/Menu.cpp
)

# Include directories
include_directories(include)

# Executable
add_executable(sms ${SOURCES})

# Compiler warnings
if(MSVC)
    target_compile_options(sms PRIVATE /W4)
else()
    target_compile_options(sms PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Create data directory
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/data)

# Install
install(TARGETS sms DESTINATION bin)

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Compiler:   ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
