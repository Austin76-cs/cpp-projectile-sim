cmake_minimum_required(VERSION 3.12)
project(ProjectileSim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(CMAKE_CXX_COMPILER_ID STREQUAL "Emscripten")
    message(STATUS "Building with Emscripten")
    # Keep flags simple and force them into the legacy CMake flag variables
    # to avoid generator support issues on older CMake.
    set(EM_BASIC_FLAGS "-sWASM=1 -sUSE_SDL=2 -sALLOW_MEMORY_GROWTH=1 -sASSERTIONS=1 -sFETCH=1 --bind")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${EM_BASIC_FLAGS}")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${EM_BASIC_FLAGS}")
    set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} ${EM_BASIC_FLAGS}")
endif()

add_library(projectile_sim
    src/Projectile.cpp
    src/Simulator.cpp
)

target_include_directories(projectile_sim PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_executable(simulator src/main.cpp)
target_link_libraries(simulator PRIVATE projectile_sim)


