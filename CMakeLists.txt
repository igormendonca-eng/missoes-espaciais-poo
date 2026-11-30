cmake_minimum_required(VERSION 3.16)

project(missoes_espaciais LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(missoes
    src/missao.cpp
    src/sonda.cpp
    src/rover.cpp
    src/satelite.cpp
    src/acervo_missoes.cpp
)

target_include_directories(missoes PUBLIC include)

target_compile_options(missoes PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Wshadow
    -Wold-style-cast
    -Wcast-align
    -Wconversion
    -Wsign-conversion
    -Wnon-virtual-dtor
    -Wdouble-promotion
    -Wformat=2
    -Werror
)

add_executable(demonstracao src/main.cpp)
target_link_libraries(demonstracao PRIVATE missoes)

