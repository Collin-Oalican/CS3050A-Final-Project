#include "gui.cpp"
#include <client.h>
Client::Client()
{
	localServer = false;
	localSocket = nullptr;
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
		if(localSocket != nullptr)
		{
			delete localSocket;
		}
		std::cout << "delete server thread" << std::endl;
	}
}

int StartServer(int adminSockfd)
{
	std::cout << "thread running"<<std::endl;
	std::cout << "========================================="<<std::endl;
	Server server = Server();
	server.setAdminSocket(adminSockfd);
	server.init(0x0100007f,12874);
	server.MainLoop();
	std::cout << "thread done"<<std::endl;

	return 0;
}

int Client::SpawnServer()
{
	localServer = true;
	std::cout << "Spawning Server" << std::endl;

	localSocket = new Socket();

	int fd = localSocket->socketPair();
	serverThread = new std::thread(StartServer,fd);
	std::cout << "========================================="<<std::endl;

	return 0;
}
int Client::Connect(int ip, int port)
{

	server.socket(ip,port);
	server.connect();
	server.send("test send\n");
	return 0;
}
int Client::MainLoop()
{
	std::cout << "Client Main" << std::endl;
	isRunning = true;
	int i=0;
	//char buff[257];
	
	while(isRunning){
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
		#ifdef linux
		struct pollfd textin;
		textin.fd = fileno(stdin);
		textin.events = POLLIN;
		textin.revents = 0;
		if(poll(&textin,1,0)==1)
		{
			std::memset(buff,0,257);
			read(fileno(stdin),buff,256);
			std::string input = std::string(buff);
			if(input.compare("q\n") == 0)
			{
				std::cout << "quiting" <<std::endl;
				if(localServer)
				{
					localSocket->send("QUIT\n");
				}
				Stop();	
			}
			else if(input.substr(0,8).compare("connect ") == 0 && input.size() >= 23)
			{
				//123.123.123.123 port
				//inet_addr() from arpa/inet.h
				int addressEnd = input.find(" ",8);
				//int ip = inet_addr(input.substr(8,addressEnd).c_str());
				int port = atoi(input.substr(addressEnd,input.size()).c_str());
				//Connect(ip,port);
			}
			else if(localServer && input.compare("i\n") == 0)
			{
				localSocket->send("test message\n");
			}
			
		}
		#endif


		if(++i>=100){
			if(localServer)
			{
				localSocket->send("QUIT\n");
			}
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
