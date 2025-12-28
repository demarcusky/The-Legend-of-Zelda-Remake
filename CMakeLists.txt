cmake_minimum_required(VERSION 3.26)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
project(TheLegendOfZelda)

find_package(SDL3 REQUIRED)
find_package(SDL3_image REQUIRED)
find_package(SDL3_ttf REQUIRED)

file(GLOB_RECURSE SOURCES "src/*.cpp")
add_executable(TLOZ ${SOURCES})
target_include_directories(TLOZ
PRIVATE
    include
    src
)

target_link_libraries(TLOZ
PRIVATE
    SDL3::SDL3
    SDL3_image::SDL3_image
    SDL3_ttf::SDL3_ttf
)