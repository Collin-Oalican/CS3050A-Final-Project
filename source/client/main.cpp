#include <print>
#include "client.cpp"
#include <cstdio>
#ifdef _WIN32
#include <windows.h>
#include <winsock.h>
#include <winsock2.h>

//#pragma comment(lib, "Ws2_32.lib")
#endif

int main(int argc, char* argv[])
{
	//initialize WPA
	#ifdef _WIN32
	WSADATA wsaData;
	int iResult = WSAStartup(MAKEWORD(2,2), &wsaData);
	if( iResult != 0)
	{
		printf("WSAStartup failed: %d\n",iResult);
		return 1;
	}

	#endif
	Client client = Client();

	std::cout << client <<" args:"<<argc<< ": ";
	for(int i = 1; i<argc; i++)
	{
		std::cout << "\""<<argv[i]<<"\", ";
	}
	std::cout << std::endl;

	
	if(argc == 2 && std::string(argv[1]).compare("server")==0)
	{
		client.init(12874);
	}
	else
	{
		client.init();
	}
	client.MainLoop();

	printf("test\n");
	return 0;
}

