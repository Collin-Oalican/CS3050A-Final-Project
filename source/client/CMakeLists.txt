cmake_minimum_required(VERSION 4.0)

add_executable(catan-client)

target_compile_definitions(catan-client PRIVATE SDL_MAIN_HANDLED)

target_sources(catan-client PRIVATE
    button.cpp
    client.cpp
    gui.cpp
    hexBoard.cpp
    hexWidget.cpp
    main.cpp
    pane.cpp
    renderer.cpp
    structureWidget.cpp
    textBox.cpp
    textInputField.cpp
    widget.cpp
)

target_link_libraries(catan-client PRIVATE compiler-options)
target_link_libraries(catan-client PRIVATE catan-shared-lib)
target_link_libraries(catan-client PRIVATE catan-server-lib) # integrated server
IF (WIN32)
	add_definitions(-DWIN32_LEAN_AND_MEAN)
	target_link_libraries(catan-client PRIVATE wsock32 ws2_32)
ENDIF()

target_link_libraries(catan-client PRIVATE glad::glad)
target_link_libraries(catan-client PRIVATE glm::glm)
target_link_libraries(catan-client PRIVATE SDL3::SDL3)
target_link_libraries(catan-client PRIVATE SDL3_ttf::SDL3_ttf)
