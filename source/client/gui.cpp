class Gui
{
	public:
		Gui()
		{
		}
		
		std::string ToString() const
		{
			return "Gui";
		}
	
		friend std::ostream & operator<<(std::ostream & _stream, const Gui &gui)
		{
			_stream << gui.ToString() << std::endl;
			return _stream;
		}
};
