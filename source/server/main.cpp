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
class Client {
	public:
		struct sockaddr address;
		socklen_t addrLen;
		int socket;
		Client(){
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
		int accept(Client client)
		{
			client.socket = ::accept(socket, &client.address, &client.addrLen);
			return client.socket;
		}
		int close()
		{
				return ::close(socket);
		}
};

int main()
{
	//using port 12000 for now
	Server server(12000, 0x0100007f); //127.0.0.1
	std::cout << server.address.sin_addr.s_addr << std::endl;
	std::cout << server.socket << std::endl;
	server.bind();
	server.listen(5);

	Client client = Client();
	server.accept(client);
	std::cout << client.socket << std::endl;
	
	server.close();

    std::println("Hello server");
    return 0;
}
