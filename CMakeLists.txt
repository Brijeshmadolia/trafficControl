cmake_minimum_required(VERSION 3.18)
project(tc_lab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBNL REQUIRED IMPORTED_TARGET libnl-route-3.0)

add_executable(tc-lab app/tc_lab.cpp)
target_link_libraries(tc-lab PRIVATE PkgConfig::LIBNL)
