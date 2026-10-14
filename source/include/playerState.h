#ifndef PLAYER_STATE_H
#define PLAYER_STATE_H 1
#include <iostream>
class PlayerState
{
	public:
		PlayerState();
		
		std::string ToString() const;
	
		friend std::ostream & operator<<(std::ostream & _stream, const PlayerState &playerState);
};
#endif
