#include <socket.h>
Socket::Socket()
{
}

Socket::~Socket()
{
	std::cout << "Socket Destructor" << std::endl;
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
