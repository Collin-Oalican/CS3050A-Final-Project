#ifndef SOCKET_H
#define SOCKET_H 1
#include <iostream>
#include <stdio.h>
#ifdef _WIN32
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#define POLLRDHUP POLLHUP

#ifdef linux
#include <sys/socket.h>
#include <sys/un.h>
#include <netinet/in.h>
#include <cstring>
#include <unistd.h>
#include <poll.h>
#endif

class Socket
{
	public:
		Socket();
		Socket(int ip, int port);
		~Socket();


		int unixSocket(std::string path);
		int socket(int ip, int port);
		int socketPair();
		int bind();
		int listen(int backlog);
		int accept(Socket* client);
		int connect();
		int recv(char* buff, size_t maxRead);
		int send(char* message, size_t msgSize);
		int send(std::string msg);
		int close();

		bool Connected();
		int poll(int event);

		int setFD(int _fd);
		int getFD();
		
		std::string ToString() const;
	
		friend std::ostream & operator<<(std::ostream & _stream, const Socket &socket);
	private:
		bool isConnected;
		int accepted(int _fd);
		#ifdef linux
		int fd;
		//struct sockaddr_in address;
		struct sockaddr* address;
		socklen_t addrLen;
		#endif
		#ifdef _WIN32
		#endif
};
#endif
