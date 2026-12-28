cmake_minimum_required(VERSION 3.24)
project(steppeguard LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(steppeguard_core STATIC
    src/entities.cpp
    src/wave_parser.cpp
)
target_include_directories(steppeguard_core PUBLIC include)

if(MSVC)
  target_compile_options(steppeguard_core PRIVATE /W4 /permissive-)
else()
  target_compile_options(steppeguard_core PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
endif()

add_executable(steppeguard src/main.cpp)
target_link_libraries(steppeguard PRIVATE steppeguard_core)
enable_testing()

add_executable(test_wave_parser tests/test_wave_parser.cpp)
target_link_libraries(test_wave_parser PRIVATE steppeguard_core)

add_executable(test_entities tests/test_entities.cpp)
target_link_libraries(test_entities PRIVATE steppeguard_core)
add_test(NAME entities_tests COMMAND test_entities)


add_test(NAME wave_parser_tests COMMAND test_wave_parser)