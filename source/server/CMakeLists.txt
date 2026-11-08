cmake_minimum_required(VERSION 4.0)

# shared server code to be used in client integrated server or dedicated server
add_library(catan-server-lib STATIC)

target_include_directories(catan-server-lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)

target_sources(catan-server-lib PRIVATE
	deck.cpp
	server.cpp
)

target_link_libraries(catan-server-lib PRIVATE compiler-options)
target_link_libraries(catan-server-lib PRIVATE catan-shared-lib)

# probably unused right now, dedicated server exeuctable
add_executable(catan-server)

target_include_directories(catan-server PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)

target_sources(catan-server PRIVATE
	deck.cpp
	server.cpp
)
target_sources(catan-server PRIVATE
    main.cpp
)

target_link_libraries(catan-server PRIVATE compiler-options)
target_link_libraries(catan-server PRIVATE catan-shared-lib)
IF (WIN32)
	add_definitions(-DWIN32_LEAN_AND_MEAN)
	target_link_libraries(catan-client PRIVATE wsock32 ws2_32)
ENDIF()
