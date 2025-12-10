cmake_minimum_required(VERSION 3.12)
project(ProjectileSim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(projectile_sim
    src/Projectile.cpp
    src/Simulator.cpp
)

target_include_directories(projectile_sim PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_executable(simulator src/main.cpp)
target_link_libraries(simulator PRIVATE projectile_sim)

