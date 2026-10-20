#include <socket.h>
Socket::Socket()
{


}
Socket::~Socket()
{
	std::cout << "Socket Destructor" << std::endl;
	close();
}

int Socket::socket(int ip, int port)
{
	#ifdef linux
	fd = ::socket(AF_INET, SOCK_STREAM,0);
	std::memset(&address, 0, sizeof(address));
	address.sin_family = AF_INET;
	address.sin_addr.s_addr = ip;
	address.sin_port = htons(port);
	#endif
	#ifdef _WIN32
	#endif
	return fd;
}

int Socket::bind()
{
	return ::bind(fd, (struct sockaddr*)&address,sizeof(address));
}
int Socket::listen(int backlog)
{
	return ::listen(fd, backlog);
}
int Socket::accept(Socket* client)
{
	struct sockaddr* address = client->getAddress();
	socklen_t len = sizeof(address);
	int socket = ::accept(fd, address, &len);
	client->setFD(socket);
	return socket;
}

int Socket::connect()
{
	#ifdef linux
	return ::connect(fd, (struct sockaddr*)&address,sizeof(address));
	#endif
	#ifdef _WIN32
	return -1;
	#endif
}

int Socket::recv(char* buff, size_t maxRead)
{
	#ifdef linux
	return ::recv(fd, buff, maxRead-1, 0);
	#endif
	#ifdef _WIN32
	return -1;
	#endif
}

int Socket::send(char* message, size_t size)
{
	#ifdef linux
	return ::send(fd, message, size,0);
	#endif
	#ifdef _WIN32
	return -1;
	#endif
}

int Socket::close()
{
	#ifdef linux
	return ::close(fd);
	#endif
	#ifdef _WIN32
	return -1;
	#endif
}

struct sockaddr* Socket::getAddress()
{
	return (struct sockaddr*)&address;
}
int Socket::setFD(int _fd)
{
	fd = _fd;
	return fd;
}

std::string Socket::ToString() const
{
	return "Socket";
}

std::ostream & operator<<(std::ostream & _stream, const Socket &socket)
{
	_stream << socket.ToString() << std::endl;
	return _stream;
}
