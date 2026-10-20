#ifndef SOCKET_H
#define SOCKET_H 1
#include <iostream>
#ifdef _WIN32
#endif

#ifdef linux
#include <sys/socket.h>
#include <netinet/in.h>
#include <cstring>
#include <unistd.h>
#endif

class Socket
{
	public:
		Socket();
		Socket(int ip, int port);
		~Socket();


		int socket(int ip, int port);
		int bind();
		int listen(int backlog);
		int accept(Socket* client);
		int connect();
		int recv(char* buff, size_t maxRead);
		int send(char* message, size_t msgSize);
		int close();
		
		struct sockaddr* getAddress();
		int setFD(int _fd);
		std::string ToString() const;
	
		friend std::ostream & operator<<(std::ostream & _stream, const Socket &socket);
	private:
		#ifdef linux
		int fd;
		struct sockaddr_in address;
		#endif
		#ifdef _WIN32
		#endif
};
#endif
