#include "world.h"
#include "chunkLoader.h"
#include "tileDefinition.h"
#include "worldEnums.h"
#include <iostream>
#include "../constants/gameConstants.h"

World::World() : chunkLoader(this->tileDefinitionRegistry)
{
}

World::~World()
{
}

void World::addChunk(const std::string& chunk)
{
	Chunk tempChunk = this->chunkLoader.loadChunk(this->tileDefinitionRegistry, chunk);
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

void World::refreshTilesAround(Tile* tile, const Vector2& selectedTile)
{
	this->refreshTileVisual(tile, selectedTile);
	this->applyTilledTransitions(selectedTile);
}

void World::refreshTileVisual(Tile* tile, const Vector2& coord)
{
	if (!tile || !tile->definition())
	{
		return;
	}
	if (!tile->tillable())
	{
		return;
	}

	int tileId = tileConstants::TILLED_SOIL_A_DEFAULT;

	int coordTotal = static_cast<int>(coord.x + coord.y);
	int coordIdx = coordTotal % 2;
	bool useB = coordIdx != 0;
	if (useB)
	{
		tileId = tileConstants::TILLED_SOIL_B_DEFAULT;
	}
	const TileDefinition* def = this->tileDefinitionRegistry.definitionFromId(tileId);
	tile->setDefinition(def);


}

void World::applyTilledTransitions(const Vector2& centeredCoord)
{
	for (const auto& offset : this->CARDINAL_OFFSETS)
	{
		Vector2 neighborCoord(centeredCoord.x + offset.x, centeredCoord.y + offset.y);

		Tile* neighbor = this->tileAt(neighborCoord);

		if (!neighbor)
		{
			continue;
		}

		if (neighbor->tilled())
		{
			continue;
		}

		bool useB = (static_cast<int> (neighborCoord.x + neighborCoord.y) % 2 != 0);

		int transitionId = useB ? this->TILLED_EDGE_A.at(offset) : this->TILLED_EDGE_B.at(offset);

		const TileDefinition* definition = this->tileDefinitionRegistry.definitionFromId(transitionId);

		if (!definition)
		{
			continue;
		}

		neighbor->setDefinition(definition);
	}
}
