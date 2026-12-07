#ifndef ROBBER_H
#define ROBBER_H
#include "board.h"
#include "playerState.h"
#include "card.h"
#include <array>
#include <vector>

class Robber {
    public:
        using ResourceCounts = std::array<int, 5>;
        // used for players with more than 7 cards when a 7 is rolled
        static int getDiscardCount(const PlayerState& player);
        // checks if they can discard what they want
        static bool canDiscard(const PlayerState& player, const ResourceCounts& resources);
        // discard the resources from player 
        static bool discardResources(PlayerState& player, const ResourceCounts& resources);
        // checks if robber can be placed on the chosen tile
        static bool canPlaceRobber(const Board& board, int tileIndex);
        // moves the robber to the chosen tile
        static bool placeRobber(Board& board, int tileIndex);
        // finds players adjacent to the robber tile
        static std::vector<int> getAdjacentPlayers(const Board& board, const std::vector<PlayerState>& players, int currentPlayerId);
        static std::vector<int> getAdjacentPlayers(const Board& board, const std::vector<PlayerState>& players, int currentPlayerId, int tileIndex);
        // steal a random resource from chosen player
        static bool stealResource(PlayerState& currentPlayer, PlayerState& targetPlayer);
};

#endif
