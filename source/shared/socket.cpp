#include <socket.h>
Socket::Socket()
{
	#ifdef linux
	sock = -1;
	address = nullptr;
	addrLen = sizeof(struct sockaddr);
	#endif
	#ifdef _WIN32
	sock = INVALID_SOCKET;
	result = NULL;
	ptr = NULL;
	#endif
	isConnected = false;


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

int Socket::socket()
{
	#ifdef linux
	if(sock != -1){
		close();
		return -1;
	}
	sock = ::socket(AF_INET, SOCK_STREAM, 0);
	return sock;
	#endif
	#ifdef _WIN32
	WSADATA wsaData;
	int iResult = WSAStartup(MAKEWORD(2,2), &wsaData);
	if(iResult != 0)
	{
		std::cout << "WSAStartup failed: "<<iResult<<std::endl;
		return -1;
	}

	ZeroMemory(&hint, sizeof(hint));
	hint.ai_family = AF_INET;
	hint.ai_socktype = SOCK_STREAM;
	hint.ai_protocol = IPPROTO_TCP;
	return 0;
	#endif
}

int Socket::unixSocket(std::string path)
{
	#ifdef linux
	if(address != NULL)
	{
		delete address;
		address = NULL;
	}
	sock = ::socket(AF_UNIX, SOCK_STREAM,0);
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
	return sock;
	#endif
	#ifdef _WIN32
	return -1;
	#endif
}

void Socket::socketPair(Socket* other)
{
	
	#ifdef linux
	int socks[2];
	socketpair(AF_UNIX,SOCK_STREAM,0, socks);
	setFD(socks[0]);
	other->setFD(socks[1]);
	#endif
	#ifdef _WIN32
	Socket list;
	list.socket();
	socket();
	other->socket();
	
	list.listen(1, "12875");
	connect("127.0.0.1","12875");
	//not sure this works if they are both on this thread?
	list.accept(other);
	#endif

}


int Socket::listen(int backlog, const char* port)
{
	#ifdef linux
	if(address != NULL)
	{
		delete address;
		address = NULL;
	}
	address = (struct sockaddr*)(new struct sockaddr_in());
	addrLen = sizeof(struct sockaddr_in);
	std::memset(address, 0, addrLen);
	((struct sockaddr_in*)address)->sin_family = AF_INET;
	((struct sockaddr_in*)address)->sin_addr.s_addr = 0x0100007f;//127.0.0.1
	((struct sockaddr_in*)address)->sin_port = htons(atoi(port));

	int iResult = ::bind(sock, (struct sockaddr*)address, addrLen);
	if (iResult != 0)
	{
		printf("bind failed: %d\n",iResult);
		return 1;
	}

	return ::listen(sock, backlog);
	#endif
	#ifdef _WIN32
	
	ZeroMemory(&hint, sizeof(hint));
	hint.ai_family = AF_INET;
	hint.ai_socktype = SOCK_STREAM;
	hint.ai_protocol = IPPROTO_TCP;
	hint.ai_flags = AI_PASSIVE;
	//server ip should be NULL?
	int iResult = getaddrinfo(NULL,port,&hint,&result);
	if (iResult != 0)
	{
		//getting WSANOTINITIALISED
		//has WSACleanup been called?
		printf("listen getaddrinfo failed: %d\n",iResult);
		WSACleanup();
		return 1;
	}

	sock = ::socket(result->ai_family, result->ai_socktype, result->ai_protocol);
	if(sock == INVALID_SOCKET)
	{
		printf("Error at socket(): %ld\n", WSAGetLastError());
		freeaddrinfo(result);
		WSACleanup();
		return 1;
	}

	iResult = ::bind(sock,result->ai_addr, (int)result->ai_addrlen);
	if(sock == INVALID_SOCKET)
	{
		printf("bind failed with error: %d\n", WSAGetLastError());
		freeaddrinfo(result);
		closesocket(sock);
		WSACleanup();
		return 1;
	}
	freeaddrinfo(result);

	iResult = ::listen(sock,backlog);
	if(iResult == INVALID_SOCKET)
	{
		printf("listen failed with error: %d\n", WSAGetLastError());
		closesocket(sock);
		WSACleanup();
		return 1;
	}


	return 0;

	#endif
}
int Socket::accept(Socket* client)
{
	#ifdef linux
	/*
	struct sockaddr* address = client->getAddress();
	socklen_t len = sizeof(address);
	int socket = ::accept(sock, address, &len);
	client->setFD(socket);
	*/
	return client->accepted(sock);
	#endif
	#ifdef _WIN32

	return client->accepted(sock);
	#endif
}

#ifdef linux
int Socket::accepted(int serv)
{
	if(!isConnected)
	{
		sock = ::accept(serv, (struct sockaddr*)address, &addrLen);
		isConnected = true;
	}
	return sock;
}
#endif
#ifdef _WIN32
int Socket::accepted(SOCKET serv)
{
	if(!isConnected)
	{
		//not listening?
		sock = ::accept(serv, NULL, NULL);
		if( sock == INVALID_SOCKET)
		{
			printf("accept failed: %ld\n",WSAGetLastError());
			closesocket(serv);
			WSACleanup();
			return 1;

		}
		isConnected = true;
	}
	return sock==INVALID_SOCKET;
}
#endif


int Socket::connect(const char* ip, const char* port)
{
	#ifdef linux
	if(address != NULL)
	{
		delete address;
		address = NULL;
	}
	if(isConnected)
	{
		close();
		return 1;
	}
	address = (struct sockaddr*)(new struct sockaddr_in());
	addrLen = sizeof(struct sockaddr_in);
	std::memset(address, 0, addrLen);
	((struct sockaddr_in*)address)->sin_family = AF_INET;
	((struct sockaddr_in*)address)->sin_addr.s_addr = inet_addr(ip);
	((struct sockaddr_in*)address)->sin_port = htons(atoi(port));


	int ret = ::connect(sock, (struct sockaddr*)address, addrLen);
	if(ret == 0)
	{
		isConnected = true;
	}
	return ret;
	#endif
	#ifdef _WIN32
	int iResult = getaddrinfo(ip,port,&hint,&result);
	if (iResult != 0)
	{
		printf("getaddrinfo failed: %d\n",iResult);
		WSACleanup();
		return 1;
	}

	for(ptr = result; ptr!=NULL; ptr=ptr->ai_next)
	{

		sock = ::socket(ptr->ai_family, ptr->ai_socktype, ptr->ai_protocol);
		if(sock == INVALID_SOCKET)
		{
			printf("Error at socket(): %ld\n", WSAGetLastError());
			freeaddrinfo(result);
			WSACleanup();
			return 1;
		}

		iResult = ::connect(sock, ptr->ai_addr, (int)ptr->ai_addrlen);
		if (iResult == SOCKET_ERROR)
		{
			::closesocket(sock);
			sock = INVALID_SOCKET;
		}
		break;
	}

	freeaddrinfo(result);

	if(sock == INVALID_SOCKET)
	{
		printf("Unable to connect to server\n");
		WSACleanup();
		return 1;
	}
	isConnected = true;


	return 0;
	#endif
}

int Socket::recv(char* buff, size_t maxRead)
{
	int64_t read = ::recv(sock, buff, maxRead, 0);
	if (read>0)
	{
		buff[read]=0;
	}
	else if (read < 0)
	{
		#ifdef linux
		printf("recv failed: %d\n",errno);
		#endif
		#ifdef _WIN32
		printf("recv failed: %d\n",WSAGetLastError());
		#endif
	}
	return read;
}

int Socket::send(char* message, size_t size)
{
	int iResult = ::send(sock, message, size,0);
	#ifdef linux
	if (iResult != size)
	{
		printf("send failed: %d\n",errno);
		::close(sock);
		return 1;
		
	}
	#endif
	#ifdef _WIN32
	if (iResult == SOCKET_ERROR)
	{
		printf("send failed: %d\n",WSAGetLastError());
		closesocket(sock);
		WSACleanup();
		return 1;
	}
	#endif
	return 0;
}
int Socket::send(std::string msg)
{
	return send(&msg[0],msg.size());
}

int Socket::close()
{
	isConnected = false;
	#ifdef linux
	int ret = ::close(sock);
	sock = -1;
	return ret;
	#endif
	#ifdef _WIN32
	closesocket(sock);
	sock = INVALID_SOCKET;
	WSACleanup();
	return 0;
	#endif
}

int Socket::poll(int event, int* revent)
{
	return poll(event, revent, 0);
}

int Socket::poll(int event, int* revent, int timeout)
{
	#ifdef linux
	struct pollfd events;
	events.fd = sock;
	events.events = event; //what we want
	events.revents = 0;
	int iResult = ::poll(&events,1,timeout);
	*revent = events.revents;
	#endif
	#ifdef _WIN32
	WSAPOLLFD events;
	events.fd = sock;
	events.events = event;
	events.revents = 0;
	int iResult = ::WSAPoll((LPWSAPOLLFD)&events,1,timeout);
	if (iResult == SOCKET_ERROR)
	{
		printf("poll failed: %d\n",Connected()==true?1:0);
		printf("poll failed: %d\n",WSAGetLastError());
		closesocket(sock);
		WSACleanup();

		return -1;
	}
	*revent = events.revents;
	#endif
	return iResult;
}

bool Socket::Connected()
{
	return isConnected;
}

#ifdef linux
int Socket::setFD(int _fd)
#endif
#ifdef _WIN32
int Socket::setFD(SOCKET _fd)
#endif
{
	if(!isConnected)
	{
		sock = _fd;
		isConnected = true;
		return sock;
	}
	return -1;
}

#ifdef linux
int Socket::getFD()
#endif
#ifdef _WIN32
SOCKET Socket::getFD()
#endif
{
	return sock;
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
