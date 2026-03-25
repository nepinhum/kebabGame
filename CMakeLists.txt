cmake_minimum_required(VERSION 3.20)

project(kebabGame LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# github.com/raysan5/raylib
find_package(raylib 5.5 REQUIRED)

file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

if(GAME_SOURCES STREQUAL "")
    message(FATAL_ERROR "No source files found in src/. Atleast, add a main.cpp to build :c")
endif()

add_executable(kebabGame ${GAME_SOURCES})
target_include_directories(kebabGame PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(kebabGame PRIVATE raylib)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/assets")
    add_custom_command(TARGET kebabGame POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/assets"
            "$<TARGET_FILE_DIR:kebabGame>/assets"
    )
endif()
