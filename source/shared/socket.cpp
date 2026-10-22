#include <socket.h>
Socket::Socket()
{
	#ifdef linux
	fd = -1;
	address = nullptr;
	addrLen = sizeof(struct sockaddr);
	isConnected = false;
	#endif


}
Socket::~Socket()
{

	#ifdef linux
	std::cout << "Socket Destructor" << std::endl;
	close();
	if(address != nullptr)
	{
		delete address;
	}
	#endif
}

int Socket::socket(int ip, int port)
{
	#ifdef linux
	fd = ::socket(AF_INET, SOCK_STREAM, 0);
	address = (struct sockaddr*)(new struct sockaddr_in());
	addrLen = sizeof(struct sockaddr_in);
	std::memset(address, 0, addrLen);
	((struct sockaddr_in*)address)->sin_family = AF_INET;
	((struct sockaddr_in*)address)->sin_addr.s_addr = ip;
	((struct sockaddr_in*)address)->sin_port = htons(port);
	return fd;
	#endif
	#ifdef _WIN32
	return -1;
	#endif
}

int Socket::unixSocket(std::string path)
{
	#ifdef linux
	fd = ::socket(AF_UNIX, SOCK_STREAM,0);
	address = (struct sockaddr*)(new struct sockaddr_un());
	addrLen = sizeof(struct sockaddr_un);
	((struct sockaddr_un*)address)->sun_family = AF_UNIX;
	char cpath[92];
	if(path.size()>=92)
	{
		memcpy(cpath, path.substr(0,92).c_str(), 92);
	}
	else
	{
		memcpy(cpath, path.c_str(), 92);
	}
	cpath[91] = 0;
	memcpy(((struct sockaddr_un*)address)->sun_path, cpath, 92);
	return fd;
	#endif
	#ifdef _WIN32
	return -1;
	#endif
}

int Socket::socketPair()
{
	
	#ifdef linux
	int fds[2];
	socketpair(AF_UNIX,SOCK_STREAM,0, fds);
	setFD(fds[0]);
	return fds[1];
	#endif
	#ifdef _WIN32
	return -1;
	#endif

}

int Socket::bind()
{
	#ifdef linux
	return ::bind(fd, (struct sockaddr*)address, addrLen);
	#endif
	#ifdef _WIN32
	return -1;
	#endif
}
int Socket::listen(int backlog)
{
	#ifdef linux
	return ::listen(fd, backlog);
	#endif
	#ifdef _WIN32
	return -1;
	#endif
}
int Socket::accept(Socket* client)
{
	#ifdef linux
	/*
	struct sockaddr* address = client->getAddress();
	socklen_t len = sizeof(address);
	int socket = ::accept(fd, address, &len);
	client->setFD(socket);
	*/
	return client->accepted(fd);
	#endif
	#ifdef _WIN32
	return -1;
	#endif
}

int Socket::accepted(int _fd)
{
	#ifdef linux
	if(!isConnected)
	{
		fd = ::accept(_fd, (struct sockaddr*)address, &addrLen);
		isConnected = true;
	}
	return fd;
	#endif
	#ifdef _WIN32
	return -1;
	#endif
}


int Socket::connect()
{
	#ifdef linux
	return ::connect(fd, (struct sockaddr*)address, addrLen);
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
int Socket::send(std::string msg)
{
	#ifdef linux
	return send(&msg[0],msg.size());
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
	#ifdef linux
	struct pollfd events;
	events.fd = fd;
	events.events = event; //what we want
	events.revents = 0;
	::poll(&events,1,0);
	return events.revents;
	#endif
	#ifdef _WIN32
	//::WSAPoll(&events,1,0);
	#endif
	return -1;
}

bool Socket::Connected()
{
	return isConnected;
}

int Socket::setFD(int _fd)
{
	#ifdef linux
	if(!isConnected)
	{
		fd = _fd;
		isConnected = true;
		return fd;
	}
	#endif
	#ifdef _WIN32
	#endif
	return -1;
}

int Socket::getFD()
{
	#ifdef linux
	return fd;
	#endif
	#ifdef _WIN32
	return -1;
	#endif
}

std::string Socket::ToString() const
{
	std::string out = "Socket: ";
	out =out +  std::to_string(1) + "\n";
	return out;
}

std::ostream & operator<<(std::ostream & _stream, const Socket &socket)
{
	_stream << socket.ToString() << std::endl;
	return _stream;
}
