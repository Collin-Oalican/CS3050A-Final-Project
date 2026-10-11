cmake_minimum_required(VERSION 4.0)

add_library(catan-shared-lib STATIC)

target_include_directories(catan-shared-lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_sources(catan-shared-lib PRIVATE
    empty.cpp # to get it to compile, does nothing
)
