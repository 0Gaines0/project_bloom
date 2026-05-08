#include "world.h"
#include "worldEnums.h"
#include <iostream>

World::World()
{
}

World::~World()
{
}

void World::addChunk(const std::string& chunk)
{
	Chunk tempChunk = this->chunkLoader.loadChunk(chunk);
	std::cout << "Loaded chunk tile count: "
	          << tempChunk.tiles().size()
	          << std::endl;
	ChunkCoord coord;
	coord.x = tempChunk.coordinate().x;
	coord.y = tempChunk.coordinate().y;
	this->m_chunkMap.insert({coord, tempChunk});
}

std::unordered_map<ChunkCoord, Chunk, ChunkCoordHash>& World::chunks() 
{
	return this->m_chunkMap;
}

const std::unordered_map<ChunkCoord, Chunk, ChunkCoordHash>& World::chunks() const
{
	return this->m_chunkMap;
}

