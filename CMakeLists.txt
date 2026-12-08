cmake_minimum_required(VERSION 3.16)

project(Any360 VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(any360
    src/xex_reader.cpp
)

target_include_directories(any360 PUBLIC include)

add_executable(any360-cli src/main.cpp)
target_link_libraries(any360-cli PRIVATE any360)

if(MSVC)
    target_compile_options(any360 PRIVATE /W4)
else()
    target_compile_options(any360 PRIVATE -Wall -Wextra -Wpedantic)
endif()
