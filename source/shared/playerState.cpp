#include <playerState.h>
PlayerState::PlayerState()
{
}

std::string PlayerState::ToString() const
{
	return "PlayerState";
}

std::ostream & operator<<(std::ostream & _stream, const PlayerState &playerState)
{
	_stream << playerState.ToString() << std::endl;
	return _stream;
}
