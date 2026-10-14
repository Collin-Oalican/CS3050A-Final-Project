#include <print>
#include <iostream>
#include <ostream>
#include "server.cpp"

int main()
{
	Server server = Server();
	std::cout << server << std::endl;
    std::println("Hello server");
    return 0;
}
