#include <print>
#include <iostream>
#include <ostream>
#include "server.cpp"

int main()
{
	Server server = Server();
	std::cout << server << std::endl;
	if (server.init(0x0100007f,12874) == 0)
	{
    	std::println("Hello server");
	}
	server.MainLoop();
    return 0;
}
