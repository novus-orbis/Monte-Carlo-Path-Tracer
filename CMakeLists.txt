cmake_minimum_required(VERSION 3.15)

project(PathTracer CXX)

add_library(PathTracer INTERFACE)

target_include_directories(PathTracer
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_include_directories(PathTracer
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
)

include(CTest)

if (BUILD_TESTING)
    add_executable(CornellBoxExample
        cornell_box_example/cornell_box.cpp
    )

    target_link_libraries(CornellBoxExample PRIVATE PathTracer)

    add_test(NAME CornellBoxExample COMMAND CornellBoxExample)
endif()