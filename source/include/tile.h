//
// Created by sabian on 10/18/2026.
//

#ifndef FINAL_TILE_H
#define FINAL_TILE_H 1
#include <cstdint>

#pragma pack(push, 1)
struct TileData{
	uint8_t number;
	uint8_t hasRobber;
	uint8_t biome;
	uint8_t resource;

};
#pragma pack(pop)

class Tile {
public:
    enum Biome {FOREST=0, PASTURE=1, FIELD=2, HILL=3, MOUNTAIN=4, DESERT=5};
    enum Resource {LUMBER=0, WOOL=1, GRAIN=2, BRICK=3, ORE=4, NONE=5};
private:
    unsigned int number;
    bool hasRobber;
    Biome biome;
    Resource resource;
    int index;

public:
    Tile(int number = 6, Biome biome = FOREST, int index = -1);

    int getNumber() const;
    bool getHasRobber() const;
    Biome getBiome() const;
    Resource getResource() const;
	struct TileData toStruct() const;
    int getIndex() const;

    void setNumber(int number);
    void setHasRobber(bool hasRobber);
    void setBiome(Biome biome);
    void setResource(Resource resource);
	int fromStruct(struct TileData data);


};


#endif //FINAL_TILE_H
