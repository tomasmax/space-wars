cmake_minimum_required(VERSION 3.20)

# Raylib 5.0 still uses old cmake_minimum_required syntax; keep compatible with CMake 4.x
set(CMAKE_POLICY_VERSION_MINIMUM 3.5 CACHE STRING "" FORCE)

project(SpaceWars CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG        5.0
    GIT_SHALLOW    TRUE
)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(raylib)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(SpaceWars ${SOURCES})

target_include_directories(SpaceWars PRIVATE src)
target_link_libraries(SpaceWars PRIVATE raylib)

target_compile_options(SpaceWars PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic>)

# Copy data directory next to binary after every build
add_custom_command(TARGET SpaceWars POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/data
        $<TARGET_FILE_DIR:SpaceWars>/data
)

if(APPLE)
    set_target_properties(SpaceWars PROPERTIES MACOSX_BUNDLE TRUE)
    target_link_libraries(SpaceWars PRIVATE
        "-framework IOKit"
        "-framework Cocoa"
        "-framework OpenGL"
    )
endif()

if(WIN32)
    set_target_properties(SpaceWars PROPERTIES
        WIN32_EXECUTABLE $<CONFIG:Release>)
endif()
