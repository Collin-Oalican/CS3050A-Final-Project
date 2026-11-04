cmake_minimum_required(VERSION 4.0)

# TODO: add cool name
project(final LANGUAGES CXX)

# shared compiler settings for client and server applications
add_library(compiler-options INTERFACE
        source/shared/Tile.cpp
        source/include/Tile.h
        source/shared/card.cpp
        source/include/card.h)

target_include_directories(compiler-options INTERFACE 
    ${CMAKE_CURRENT_SOURCE_DIR}/shared
)

target_compile_features(compiler-options INTERFACE cxx_std_23)

# may need to adjust these if it's too strict
if(MSVC)
    target_compile_options(compiler-options INTERFACE
        /W4 /WX /permissive- /EHsc
        /wd4324 # ignore warning about explicitly padded struct
    )
else()
    target_compile_options(compiler-options INTERFACE
        -Wall -Wextra -Wpedantic -Werror
    )
    # stops outdated default clion compiler from breaking on windows
    target_link_libraries(compiler-options INTERFACE stdc++exp)
endif()

# cross compiling for testing
#set(VCPKG_CMAKE_SYSTEM_NAME "")
#list(APPEND CMAKE_PREFIX_PATH "./vcpkg_installed/x64-linux/share/")
IF(WIN32)
	list(APPEND CMAKE_PREFIX_PATH "./vcpkg_installed/x64-windows/share/")
	#	list(APPEND CMAKE_PREFIX_PATH "./vcpkg_installed/x64-linux/share/")
ENDIF()
IF(LINUX)
	list(APPEND CMAKE_PREFIX_PATH "./vcpkg_installed/x64-linux/share/")
ENDIF()


# temporary, not sure the best way to handle this - Collin O
target_compile_definitions(compiler-options INTERFACE ASSET_DIR="${CMAKE_SOURCE_DIR}/assets")

find_package(glad CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_ttf CONFIG REQUIRED)

add_subdirectory(source)
