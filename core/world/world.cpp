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

void World::refreshTilesArea(const Vector2& selectedTile)
{
	for (int y = -1; y <= 1; y++)
	{
		for (int x = -1; x <= 1; x++)
		{
			Vector2 coord(selectedTile.x + x, selectedTile.y + y);
			Tile* tile = this->tileAt(coord);
			this->refreshTileVisual(tile, coord);
		}
	}

	this->applyTilledTransitions(selectedTile);
}

void World::refreshTileVisual(Tile* tile, const Vector2& coord)
{
	if (!tile || !tile->definition())
	{
		return;
	}

	if (!tile->tilled())
	{
		return;
	}

	int tileId = tileConstants::TILLED_SOIL_A_DEFAULT;
	bool useB = static_cast<int>(coord.x + coord.y) % 2 == 0;

	if (useB)
	{
		tileId = tileConstants::TILLED_SOIL_B_DEFAULT;
	}

	const TileDefinition* def = this->tileDefinitionRegistry.definitionFromId(tileId);
	if(def)
	{
		tile->setDefinition(def);
	}
}

void World::applyTilledTransitions(const Vector2& centeredCoord)
{
	for (int y = -1; y <= 1; y++)
	{
		for (int x = -1; x <= 1; x++)
		{
			Vector2 coord(centeredCoord.x + x, centeredCoord.y + y);

			Tile* tile = this->tileAt(coord);

			if (!tile || tile->tilled())
			{
				continue;
			}

			bool useB = (static_cast<int>(coord.x + coord.y) % 2 == 0);

			int transitionId = -1;

			if (this->isTilled(Vector2(coord.x, coord.y - 1)))
			{
				transitionId = useB ? tileConstants::GRASS_TILLED_BOTTOM_B
				                    : tileConstants::GRASS_TILLED_BOTTOM_A;
			}
			else if (this->isTilled(Vector2(coord.x + 1, coord.y)))
			{
				transitionId = useB ? tileConstants::GRASS_TILLED_LEFT_B
				                    : tileConstants::GRASS_TILLED_LEFT_A;
			}
			else if (this->isTilled(Vector2(coord.x, coord.y + 1)))
			{
				transitionId = useB ? tileConstants::GRASS_TILLED_TOP_B
				                    : tileConstants::GRASS_TILLED_TOP_A;
			}
			else if (this->isTilled(Vector2(coord.x - 1, coord.y)))
			{
				transitionId = useB ? tileConstants::GRASS_TILLED_RIGHT_B
				                    : tileConstants::GRASS_TILLED_RIGHT_A;
			}

			else if (this->isTilled(Vector2(coord.x - 1, coord.y - 1)))
			{
				//CHANGED
				transitionId = useB ? tileConstants::GRASS_TILLED_BOTTOM_RIGHT_B
				                    : tileConstants::GRASS_TILLED_BOTTOM_RIGHT_A;
			}
			else if (this->isTilled(Vector2(coord.x + 1, coord.y - 1)))
			{
				transitionId = useB ? tileConstants::GRASS_TILLED_BOTTOM_LEFT_B
				                    : tileConstants::GRASS_TILLED_BOTTOM_LEFT_A;
			}
			else if (this->isTilled(Vector2(coord.x + 1, coord.y + 1)))
			{
				transitionId = useB ? tileConstants::GRASS_TILLED_TOP_LEFT_B
				                    : tileConstants::GRASS_TILLED_TOP_LEFT_A;
			}
			else if (this->isTilled(Vector2(coord.x - 1, coord.y + 1)))
			{
				transitionId = useB ? tileConstants::GRASS_TILLED_TOP_RIGHT_B
				                    : tileConstants::GRASS_TILLED_TOP_RIGHT_A;
			}

			if (transitionId == -1)
			{
				continue;
			}

			const TileDefinition* definition =
				this->tileDefinitionRegistry.definitionFromId(transitionId);

			if (!definition)
			{
				continue;
			}

			tile->setDefinition(definition);
		}
	}
}

bool World::isTilled(const Vector2& coord)
{
	Tile* tile = this->tileAt(coord);

	return tile && tile->tilled();
}
