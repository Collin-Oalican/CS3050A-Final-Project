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

class Socket
{
	public:
		struct sockaddr_in address;
		int fd;
		Socket(int ip, int port)
		{
			fd = ::socket(AF_INET, SOCK_STREAM,0);
			bzero(&address, sizeof(address));
			address.sin_family = AF_INET;
			address.sin_addr.s_addr = ip;
			address.sin_port = htons(port);
		}
		int connect()
		{
			return ::connect(fd, (struct sockaddr*)&address,sizeof(address));
		}
		int close()
		{
			return ::close(fd);
		}
	
};

int main()
{
	int ip = 0x0100007f;
	int port = 12874;
	Socket server = Socket(ip, port);
	server.connect();


	std::string msg = "test client message\n";
	printf("%s",&msg[0]);
	send(server.fd, &msg[0], sizeof(msg),0);

	char buffer[1024];
	bzero(&buffer, 1024);
	int nret = recv(server.fd,buffer,sizeof(buffer)-1, 0);
	std::cout << "msg "<< nret << ": "<< buffer << std::endl;
	server.close();
    std::println("Hello client");
    return 0;
}
