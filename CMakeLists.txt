cmake_minimum_required(VERSION 4.0)

if(WIN32)
    set(VCPKG_TARGET_TRIPLET "x64-windows" CACHE STRING "")
elseif(UNIX)
    set(VCPKG_TARGET_TRIPLET "x64-linux-dynamic" CACHE STRING "")
endif()

# TODO: add cool name
project(final LANGUAGES C CXX)

# shared compiler settings for client and server applications
add_library(compiler-options INTERFACE)

target_include_directories(compiler-options INTERFACE 
    ${CMAKE_CURRENT_SOURCE_DIR}/shared
    ${CMAKE_CURRENT_SOURCE_DIR}/source/include
	${CMAKE_CURRENT_SOURCE_DIR}/external/SDL_ttf/include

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
		-Wall -Wextra -Wpedantic -Werror -ggdb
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

#set(SDLTTF_VENDORED ON)
#add_subdirectory(external/SDL_ttf EXCLUDE_FROM_ALL)

add_subdirectory(source)
