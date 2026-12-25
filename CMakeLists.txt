
cmake_minimum_required(VERSION 3.16)
project(sysops LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra)

add_library(utils STATIC src/utils.cpp)
target_include_directories(utils PUBLIC include)

foreach(tool linuxos localhost lprocess secdisks softwarenv)
    add_executable(${tool} src/${tool}.cpp)
    target_link_libraries(${tool} PRIVATE utils)
endforeach()
