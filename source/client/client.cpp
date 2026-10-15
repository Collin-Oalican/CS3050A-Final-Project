#include "gui.cpp"
#include <client.h>
Client::Client()
{
	localServer = false;
}

Client::~Client()
{
	std::cout << "Client Destructor" << std::endl;
	if(localServer)
	{
		// if the server is still running wait for it
		if(serverThread->joinable())
		{
			serverThread->join();
		}
		delete serverThread;
		std::cout << "delete server thread" << std::endl;
	}
}

int StartServer()
{
	std::cout << "thread running"<<std::endl;
	std::cout << "========================================="<<std::endl;
	Server server = Server();
	server.MainLoop();
	std::cout << "thread done"<<std::endl;

	return 1;
}

int Client::SpawnServer()
{
	localServer = true;
	std::cout << "Spawning Server" << std::endl;

	serverThread = new std::thread(StartServer);
	std::cout << "========================================="<<std::endl;
	return 0;
}

int Client::MainLoop()
{
	std::cout << "Client Main" << std::endl;
	isRunning = true;
	int i=0;
	while(isRunning){
		std::cout << i << std::endl;
		std::this_thread::sleep_for(std::chrono::milliseconds(100));

		if(++i>=100){
			Stop();
		}
	}
	return 0;
}

int Client::Stop()
{
	std::cout << "Client stop" << std::endl;
	isRunning = false;
	return isRunning;
}

std::string Client::ToString() const
{
	return "Client";
}

std::ostream & operator<<(std::ostream & _stream, const Client &client)
{
	_stream << client.ToString();
	return _stream;
}
