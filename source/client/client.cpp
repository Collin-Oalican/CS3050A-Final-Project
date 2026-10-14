#include "gui.cpp"
#include <client.h>
Client::Client()
{
}

std::string Client::ToString() const
{
	return "Client";
}

std::ostream & operator<<(std::ostream & _stream, const Client &client)
{
	_stream << client.ToString() << std::endl;
	return _stream;
}
