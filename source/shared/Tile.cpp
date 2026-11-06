//
// Created by sabian on 10/18/2026.
//

#include <Tile.h>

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
