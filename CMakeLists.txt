cmake_minimum_required(VERSION 3.15)

project(PathTracer LANGUAGES CXX)

add_library(PathTracer INTERFACE)

target_include_directories(PathTracer
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
        $<INSTALL_INTERFACE:include>
)

include(CTest)

if (BUILD_TESTING)
    add_executable(cornell_box example_scenes/cornell_box.cpp)
    add_executable(glass_bubble example_scenes/glass_bubble.cpp)

    target_link_libraries(cornell_box PRIVATE PathTracer)
    target_link_libraries(glass_bubble PRIVATE PathTracer)

    add_test(NAME CornellBox COMMAND cornell_box)
    add_test(NAME GlassBubble COMMAND glass_bubble)
endif()