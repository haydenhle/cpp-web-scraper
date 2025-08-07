# CMakeLists.txt
# Configuration file for building the project with CMake

cmake_minimum_required(VERSION 3.10)

# Name of the project
project(cpp_web_scraper)

# Set the C++ standard to C++17
set(CMAKE_CXX_STANDARD 17)

# Add the 'include' directory so the compiler can find header files
include_directories(include)

# Find the CURL library on the system
find_package(CURL REQUIRED)

# Create an executable named 'webscraper' with the listed source files
add_executable(webscraper main.cpp src/scraper.cpp)

# Link the CURL library to our executable
target_link_libraries(webscraper CURL::libcurl)
