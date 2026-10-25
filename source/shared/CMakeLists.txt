cmake_minimum_required(VERSION 4.0)

add_library(catan-shared-lib STATIC)

target_include_directories(catan-shared-lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include) # im sure theres a better way to do this but I dont remember atm

target_sources(catan-shared-lib PRIVATE
    empty.cpp # to get it to compile, does nothing
	board.cpp
	card.cpp
	playerState.cpp
	socket.cpp
	Tile.cpp
	supply.cpp
	vertex.cpp
	edge.cpp
)
IF (WIN32)
	add_definitions(-DWIN32_LEAN_AND_MEAN)
	target_link_libraries(catan-shared-lib PRIVATE wsock32 ws2_32 )
ENDIF()
