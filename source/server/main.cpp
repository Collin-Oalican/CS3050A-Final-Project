#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#include <netdb.h>
#include <poll.h>
#include <ostream>
#include <iostream>
#include <print>
class Client
{
	public:
		struct sockaddr address;
		socklen_t addrLen;
		int socket;
		Client()
		{
			addrLen = sizeof(address);
		}
			
};

class Server
{
	public:
		struct sockaddr_in address;
		int socket;

		Server(int serverPort, int ip)
		{
			socket = ::socket(AF_INET, SOCK_STREAM,0);
			bzero(&address, sizeof(address));
			address.sin_family = AF_INET;
			address.sin_addr.s_addr = ip;
			address.sin_port = htons(serverPort);

		}
		int bind()
		{
			return ::bind(socket, (struct sockaddr*)&address,sizeof(address));
		}
		int listen(int backlog)
		{
			return ::listen(socket, backlog);
		}
		int accept(Client* client)
		{
			client->socket = ::accept(socket, &client->address, &client->addrLen);
			return client->socket;
		}
		int close()
		{
			return ::close(socket);
		}
		// not yet sure how(or if) this should be done
		/*
		char* recv(Client client)
		{
			char buffer[1024];
			bzero(&buffer, 1024);
			::recv(client.socket, buffer, sizeof(buffer)-1, 0); // ensure zero termination to prevent overflow
			return &buffer
		}
		*/
};

int main()
{
	//using port 12874 for now
	Server server(12874, 0x0100007f); //127.0.0.1
	if (server.socket == -1)
	{
		std::cout << "socket creation fail" << std::endl;
	}
	if (server.bind() != 0)
	{
		std::cout << "bind fail" << std::endl;
	}
	if (server.listen(5) != 0)
	{
		std::cout << "listen fail" << std::endl;
	}

	Client client = Client();
	server.accept(&client);

	char buffer[1024];
	bzero(&buffer, 1024);
	int nret = recv(client.socket,buffer,sizeof(buffer)-1, 0);
	std::cout << "msg "<< nret << ": "<< buffer << std::endl;
	
	std::string msg = "test\n";
	printf("%s",&msg[0]);
	send(client.socket, &msg[0], sizeof(msg),0);
	
	server.close();

    std::println("Hello server");
    return 0;
}
