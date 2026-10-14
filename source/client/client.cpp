#include "../shared/board.cpp"
#include "../shared/playerState.cpp"
#include "../shared/Socket.cpp"
#include "../server/Server.cpp"
#include "gui.cpp"
class Client
{
	public:
		Client()
		{
		}

		std::string ToString() const
		{
			return "Client";
		}
	
		friend std::ostream & operator<<(std::ostream & _stream, const Client &client)
		{
			_stream << client.ToString() << std::endl;
			return _stream;
		}
	private:
		PlayerState playerState;
		Board board; // local copy
		Gui gui;
		Socket serverConnection;
		Server server; // only if we need to run the server
};


