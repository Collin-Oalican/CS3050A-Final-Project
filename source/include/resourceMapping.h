#ifndef RESOURCE_MAPPING_H
#define RESOURCE_MAPPING_H 1
#include <stdexcept>
#include "Tile.h"
#include "playerState.h"

// used for converts player state resources to a resource type
inline ResourceType toResourceType(Tile::Resource resource)
{
    switch(resource)
    {
        case Tile::Resource::LUMBER:
            return ResourceType::WOOD;
        case Tile::Resource::BRICK:
            return ResourceType::BRICK;
        case Tile::Resource::WOOL:
            return ResourceType::SHEEP;
        case Tile::Resource::GRAIN:
            return ResourceType::WHEAT;
        case Tile::Resource::ORE:
            return ResourceType::ORE;
        break;
    }
    throw std::invalid_argument("Invalid resource type");
};
#endif