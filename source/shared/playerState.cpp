class PlayerState
{
	public:
		PlayerState()
		{
		}
		
		std::string ToString() const
		{
			return "PlayerState";
		}
	
		friend std::ostream & operator<<(std::ostream & _stream, const PlayerState &playerState)
		{
			_stream << playerState.ToString() << std::endl;
			return _stream;
		}
};
