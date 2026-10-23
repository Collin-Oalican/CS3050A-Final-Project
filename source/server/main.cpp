#include <print>
#include <iostream>
#include <ostream>
#include <cstring>
#include "server.cpp"
#include <socket.h>

int main()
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
	
	//listen test working
	/*
	Socket test;
	test.socket();
	test.listen(1,"12874");

	Socket client;
	client.socket();

	int revent = 0;
	int ret =test.poll(POLLRDNORM,&revent,10000);
	std::cout<<(revent==POLLRDNORM)<<" "<<ret<<std::endl;
	ret = test.accept(&client);
	test.close();

	client.send("test message\n");
	ret =client.poll(POLLRDNORM,&revent,10000);
	std::cout<<(revent==POLLRDNORM)<<" "<<ret<<std::endl;
	char buff[1024];
	std::memset(buff,0,sizeof(buff));
	ret = client.recv(buff,1024);
	std::cout <<ret<<": "<< buff <<std::endl;
	client.send("message 2\n");
	client.close();
	*/

	//client test works
	/*
	Socket serv;
	serv.socket();
	serv.connect("127.0.0.1","12874");
	serv.send("test message");
	char buff[1024];
	std::memset(buff,0,sizeof(buff));
	serv.recv(buff,1024);
	std::cout << buff <<std::endl;

	serv.close();
	*/

	Server server = Server();
	std::cout << server << std::endl;
	if (server.init("12874") == 0)
	{
		std::println("Hello server");
	}
	server.MainLoop();
	return 0;
}
