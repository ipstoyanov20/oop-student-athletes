cmake_minimum_required(VERSION 3.15)
project(StudentAthletes LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(students
    src/main.cpp
    src/Student.cpp
    src/Player.cpp
)

if (MSVC)
    # /utf-8 - изходният код и низовете са в UTF-8 (нужно за кирилицата)
    target_compile_options(students PRIVATE /utf-8 /W4)
else()
    target_compile_options(students PRIVATE -Wall -Wextra -pedantic)
endif()
