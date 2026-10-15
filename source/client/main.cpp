#include <print>
#include "client.cpp"

int main(int argc, char* argv[])
{
	Client client = Client();

	std::cout << client <<" args:"<<argc<< ": ";
	for(int i = 1; i<argc; i++)
	{
		std::cout << "\""<<argv[i]<<"\", ";
	}
	std::cout << std::endl;

	
	if(argc == 2 && std::string(argv[1]).compare("server")==0)
	{
		client.SpawnServer();
	}

	client.MainLoop();

    return 0;
}
