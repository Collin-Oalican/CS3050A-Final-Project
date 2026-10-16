#include "client.h"

#include <iostream>

int main()
{
	Client client = Client();
	std::cout << client << std::endl;

    client.Run();

    return 0;
}
