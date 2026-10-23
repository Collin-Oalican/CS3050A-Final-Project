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

int StartServer(Socket *adminSock)
{
	std::cout << "thread running"<<std::endl;
	std::cout << "========================================="<<std::endl;
	Server server = Server();
	server.setAdminSocket(adminSock);
	std::string port = "12874";
	server.init(port.c_str());
	server.MainLoop();
	std::cout << "thread done"<<std::endl;

	return 0;
}

int Client::SpawnServer()
{
	localServer = true;
	std::cout << "Spawning Server" << std::endl;

	localSocket = new Socket();
	clientSocket = new Socket();

	localSocket->socketPair(clientSocket);
	std::string msg = "test message";
	std::cout << "sending: "<<msg<<std::endl;
	clientSocket->send(msg);
	char buff[1025];
	localSocket->recv(buff,1024);
	std::cout << "recv: "<<buff << std::endl;

//	serverThread = new std::thread(StartServer, &clientSock);
	std::cout << "========================================="<<std::endl;

	return 0;
}
int Client::Connect(const char* ip, const char* port)
{

	server.socket();
	server.connect(ip, port);
	server.send("test send\n");
	return 0;
}

int asyncReadCin(std::mutex* mut, std::string* output)
{
	std::lock_guard<std::mutex> guard(*mut);
	char buff[257];
	buff[257]=0;
	std::cin.getline(buff,256,'\n');
	*output = buff;

	return output->size();
}


int Client::MainLoop()
{
	std::cout << "Client Main" << std::endl;
	isRunning = true;
	int i=0;
	
	std::mutex mut;
	std::string input;
	std::thread inputThread(asyncReadCin,&mut,&input);
	while(isRunning){
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
		if(mut.try_lock())
		{
			if(input.compare("q\r") == 0 || input.compare("q") == 0)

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
				//int addressEnd = input.find(" ",8);
				//int ip = inet_addr(input.substr(8,addressEnd).c_str());
				//int port = atoi(input.substr(addressEnd,input.size()).c_str());
				//Connect(ip,port);
			}
			else if(localServer && input.compare("i\n") == 0)
			{
				localSocket->send("test message\n");
			}
			mut.unlock();
			inputThread.join();
			if(isRunning)
			{
				inputThread = std::thread(asyncReadCin,&mut,&input);
			}

		}


		if(++i>=10000){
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
