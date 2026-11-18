cmake_minimum_required(VERSION 4.0)

add_executable(catan-client)

target_compile_definitions(catan-client PRIVATE SDL_MAIN_HANDLED)

target_sources(catan-client PRIVATE
    button.cpp
    client.cpp
    gui.cpp
    main.cpp
    pane.cpp
    renderer.cpp
    textBox.cpp
    widget.cpp
)

target_link_libraries(catan-client PRIVATE compiler-options)
target_link_libraries(catan-client PRIVATE catan-shared-lib)
target_link_libraries(catan-client PRIVATE catan-server-lib) # integrated server
IF (WIN32)
	add_definitions(-DWIN32_LEAN_AND_MEAN)
	target_link_libraries(catan-client PRIVATE wsock32 ws2_32 )
ENDIF()

target_link_libraries(catan-client PRIVATE glad::glad)
target_link_libraries(catan-client PRIVATE glm::glm)
target_link_libraries(catan-client PRIVATE SDL3::SDL3)
#target_link_libraries(catan-client PRIVATE SDL3_ttf::SDL3_ttf)

#manually link since cmake keeps trying to use something else
target_link_libraries(catan-client PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../../external/SDL_ttf/libSDL3_ttf.so)
