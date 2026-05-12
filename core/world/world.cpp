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

Tile* World::tileAt(const Vector2& selectedTile)
{
	int chunkX = selectedTile.x / ChunkConstants::WIDTH;
	int chunkY = selectedTile.y / ChunkConstants::HEIGHT;

	ChunkCoord chunkCoord;
	chunkCoord.x = chunkX;
	chunkCoord.y = chunkY;

	auto it = this->m_chunkMap.find(chunkCoord);
	if (it == this->m_chunkMap.end())
	{
		return nullptr;
	}

	Chunk& chunk = it->second; 

	int localX = static_cast<int>(selectedTile.x) % ChunkConstants::WIDTH;
	int localY = static_cast<int>(selectedTile.y) % ChunkConstants::HEIGHT;

	return &chunk.tileAt(localX, localY);

}

