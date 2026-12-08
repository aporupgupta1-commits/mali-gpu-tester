cmake_minimum_required(VERSION 3.22.1)
project(gpucheck)

add_library(gpucheck SHARED gpucheck.cpp)

find_library(vulkan-lib vulkan)
find_library(log-lib log)

target_link_libraries(
    gpucheck
    ${vulkan-lib}
    ${log-lib}
)
