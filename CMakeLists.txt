cmake_minimum_required(VERSION 3.10)
project(problem_025)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(code
  src/main.cpp
  vendor/ppca/lang.cpp
)

target_include_directories(code PRIVATE )
target_compile_options(code PRIVATE -O2 -pipe -s)

