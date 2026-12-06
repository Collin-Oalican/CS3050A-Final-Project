//
// Created by sabian on 10/18/2026.
//

#include <tile.h>

Tile::Tile(int number, Biome biome, int index): biome(biome), index(index){
    if (biome == DESERT) {
        this->hasRobber = true;
        this->number = -1;
    } else {
        this->hasRobber = false;
        this->number = number;
    }
    resource = static_cast<Resource>(biome);
}

int Tile::getNumber() const {
    return number;
}
bool Tile::getHasRobber() const{
    return hasRobber;
}
Tile::Biome Tile::getBiome() const {
    return biome;
}
Tile::Resource Tile::getResource() const {
    return resource;
}
int Tile::getIndex() const {
    return index;
}


struct TileData Tile::toStruct() const
{
	struct TileData data;
	data.number = (uint8_t)number;
	data.hasRobber = (uint8_t)hasRobber;
	data.biome = (uint8_t)biome;
	data.resource = (uint8_t)resource;
	return data;
}
void Tile::setNumber(int newNumber) {
    number = newNumber;
}
void Tile::setHasRobber(bool newHasRobber) {
    hasRobber = newHasRobber;
}
void Tile::setBiome(Biome newBiome) {
    biome = newBiome;
}
void Tile::setResource(Resource newResource) {
    resource = newResource;
}
int Tile::fromStruct(struct TileData data)
{
	if (data.number == 255) {
        number = -1;
    } else {
        number = data.number;
    }
	hasRobber = (bool)data.hasRobber;
	biome = Biome(data.biome);
	resource = Resource(data.resource);
	return 0;
}
