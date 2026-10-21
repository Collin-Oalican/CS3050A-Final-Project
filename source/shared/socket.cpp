#include <socket.h>
Socket::Socket()
{
	fd = -1;
	addrLen = sizeof(address);
	isConnected = false;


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
	std::memset(&address, 0, addrLen);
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
	return ::bind(fd, (struct sockaddr*)&address, addrLen);
}
int Socket::listen(int backlog)
{
	return ::listen(fd, backlog);
}
int Socket::accept(Socket* client)
{
	/*
	struct sockaddr* address = client->getAddress();
	socklen_t len = sizeof(address);
	int socket = ::accept(fd, address, &len);
	client->setFD(socket);
	*/
	return client->accepted(fd);
}

int Socket::accepted(int _fd)
{
	if(!isConnected)
	{
		fd = ::accept(_fd, (struct sockaddr*)&address, &addrLen);
		isConnected = true;
	}
	return fd;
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
	ssize_t read = ::recv(fd, buff, maxRead, 0);
	if (read>0)
	{
		buff[std::min((size_t)read,maxRead)]=0;
	}
	return read;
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
	isConnected = false;
	return ::close(fd);
	#endif
	#ifdef _WIN32
	return -1;
	#endif
}


int Socket::poll(int event)
{
	struct pollfd events;
	events.fd = fd;
	events.events = event; //what we want
	events.revents = 0;
	#ifdef linux
	::poll(&events,1,0);
	#endif
	#ifdef _WIN32
	::WSAPoll(&events,1,0);
	#endif
	return events.revents;
}

bool Socket::Connected()
{
	return isConnected;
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
