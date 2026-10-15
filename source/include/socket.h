#ifndef SOCKET_H
#define SOCKET_H 1
#include <iostream>
class Socket
{
	public:
		Socket();
		~Socket();
		
		std::string ToString() const;
	
		friend std::ostream & operator<<(std::ostream & _stream, const Socket &socket);
};
#endif
