cmake_minimum_required(VERSION 3.26)
project(TheLegendOfZelda)

find_package(SDL3 REQUIRED)
find_package(SDL3_image REQUIRED)

add_executable(TLOZ src/main.cpp src/game.cpp)
target_include_directories(TLOZ
PRIVATE
    include
)

target_link_libraries(TLOZ
PRIVATE
    SDL3::SDL3
    SDL3_image::SDL3_image
)