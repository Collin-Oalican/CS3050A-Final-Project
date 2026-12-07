#include "robber.h"
#include <random>
#include <algorithm>
#include <set>

// resource list local to this file
namespace {
    // known at compile time
    constexpr std::array<Tile::Resource, 5> resourceTypes = {
        Tile::Resource::LUMBER,
        Tile::Resource::WOOL,
        Tile::Resource::GRAIN,
        Tile::Resource::BRICK,
        Tile::Resource::ORE
    };
}

// calculates how many cards a player must discard when a 7 is rolled 
// and they have more than 7 cards
int Robber::getDiscardCount(const PlayerState& player)
{
    const int total = player.getTotalResources();
    //player has more than 7 cards, discard half, if not discard nothing
    return total > 7 ? total / 2 : 0;
}

// validate discards
bool Robber::canDiscard(const PlayerState& player, const ResourceCounts& resources)
{
    const int required = getDiscardCount(player);
    int selected = 0;
    for (std::size_t i = 0; i < resourceTypes.size(); ++i)
    {
        const int amount = resources[i];
        // reject negative resources the player doesnt own
        if (amount < 0 || amount > player.getResource(resourceTypes[i]))
        {
            return false;
        }
        // reject selections that go over the total needed to discard
        if (amount > required - selected)
        {
            return false;
        }
        selected += amount;
    }
    return selected == required;
}

// discard chosen resources when canDiscard is true 
bool Robber::discardResources(PlayerState& player, const ResourceCounts& resources)
{
    if (!canDiscard(player, resources))
    {
        return false;
    }
    for (std::size_t i = 0; i < resources.size(); ++i)
    {
        player.removeResource(resourceTypes[i], resources[i]);
    }
    return true;
}

// checks destination exists and isn't the previous tile the robber was at
bool Robber::canPlaceRobber(const Board& board, int tileIndex)
{
    return tileIndex >= 0 && tileIndex < static_cast<int>(board.getTiles().size()) && tileIndex != board.getRobberTile();
}

// move robber to valid destination
bool Robber::placeRobber(Board& board, int tileIndex)
{
    if (!canPlaceRobber(board, tileIndex))
    {
        return false;
    }
    // updates the robbers index and tile flags
    board.setRobberTile(tileIndex);
    return true;
}

// find opponents who have buildings touching the robbers tile for stealing
std::vector<int> Robber::getAdjacentPlayers(const Board& board, const std::vector<PlayerState>& players, int currentPlayerId)
{
	return getAdjacentPlayers(board, players, currentPlayerId, board.getRobberTile());
}
std::vector<int> Robber::getAdjacentPlayers(const Board& board, const std::vector<PlayerState>& players, int currentPlayerId, int tileIndex)
{
    // stores id once for each player
    std::set<int> availablePlayers;
    // get vertices surrounding the robbers tile
    const auto& corners = board.getTileVertices(tileIndex);
    for (const Vertex* vertex : corners)
    {
        // if vertex are empty theres no one to steal from
        if (!vertex->isOccupied())
        {
            continue;
        }
        const int ownerId = vertex->getOwnerId();
        // cant steal from self
        if (ownerId == currentPlayerId)
        {
            continue;
        }
        // search player list for buildings owner
        const auto owner = std::find_if(players.begin(), players.end(),
            [ownerId](const PlayerState& player) {
                return player.getPlayerId() == ownerId;
            });
        // can only steal from those with adjacent buildings and resources
        if (owner != players.end() && owner->getTotalResources() > 0)
        {
            availablePlayers.insert(ownerId);
        }
    }
    return std::vector<int>(availablePlayers.begin(), availablePlayers.end());
}

// transfer a randomly selected resource from target to player with the robber
bool Robber::stealResource(PlayerState& currentPlayer, PlayerState& targetPlayer)
{
    if (currentPlayer.getPlayerId() == targetPlayer.getPlayerId())
    {
        return false;
    }
    // rejects empty hand and prevents adding over max
    const int totalResources = targetPlayer.getTotalResources();
    if (totalResources == 0)
    {
        return false;
    }
    // generates pseudrandom numbers used for selecting random card,
    // keeps generator between calls
    static thread_local std::mt19937 generator(std::random_device{}());
    std::uniform_int_distribution<int> distribution(0, totalResources - 1);
    int randomIndex = distribution(generator);
    for (const Tile::Resource type : resourceTypes)
    {
        const int count = targetPlayer.getResource(type);
        if (randomIndex < count)
        {
            targetPlayer.removeResource(type, 1);
            currentPlayer.addResource(type, 1);
            return true;
        }
        randomIndex -= count;
    }
    return false;
}
