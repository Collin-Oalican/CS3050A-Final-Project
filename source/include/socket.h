#ifndef SOCKET_H
#define SOCKET_H 1
#include <iostream>
#include <stdio.h>
#include <cstdint>
#include <string>
#include <stddef.h>
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#define POLLRDHUP POLLHUP
#endif

#ifdef linux
#include <sys/socket.h>
#include <sys/un.h>
#include <netinet/in.h>
#include <cstring>
#include <unistd.h>
#include <poll.h>
#include <arpa/inet.h>
#endif


class Socket
{
	public:
		Socket();
		Socket(int ip, int port);
		~Socket();


		int unixSocket(std::string path);
		int socket();
		void socketPair(Socket *otherSock);
		int listen(int backlog, const char* port);
		int accept(Socket* client);
		int connect(const char* ip, const char* port);
		int recv(char* buff, size_t maxRead);
		int send(char* message, size_t msgSize);
		int send(std::string msg);
		int close();

		bool Connected();
		int poll(int event, int* revent);
		int poll(int event, int* revent, int timeout);

		#ifdef linux
		int setFD(int _sock);
		int getFD();
		#endif
		#ifdef _WIN32
		int setFD(SOCKET _sock);
		SOCKET getFD();
		#endif
		
		std::string ToString() const;
	
		friend std::ostream & operator<<(std::ostream & _stream, const Socket &socket);
	private:
		bool isConnected;
		#ifdef linux
		int accepted(int _sock);
		int sock;
		//struct sockaddr_in address;
		struct sockaddr* address;
		uint32_t addrLen = 0xaabbccdd;


		#endif
		#ifdef _WIN32
		int accepted(SOCKET _sock);
		struct addrinfo *result = NULL,
			*ptr = NULL,
			hint;
		SOCKET sock;
		#endif
};
#endif
