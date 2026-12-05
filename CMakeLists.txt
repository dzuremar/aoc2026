cmake_minimum_required(VERSION 3.20)

project(aoc2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Boost REQUIRED COMPONENTS url)
find_package(OpenSSL REQUIRED)

add_executable(aoc2026 src/main.cpp)

target_link_libraries(aoc2026 PRIVATE Boost::headers Boost::url OpenSSL::SSL OpenSSL::Crypto)
