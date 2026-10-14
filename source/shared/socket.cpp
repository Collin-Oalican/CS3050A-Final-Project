class Socket
{
	public:
		Socket()
		{
		}
		
		std::string ToString() const
		{
			return "Socket";
		}
	
		friend std::ostream & operator<<(std::ostream & _stream, const Socket &socket)
		{
			_stream << socket.ToString() << std::endl;
			return _stream;
		}
};
