#pragma once 

#include "worldEnums.h"
#include <unordered_map>
#include <vector>
#include "chunk.h"
#include "chunkLoader.h"
#include "tileDefinitionRegistry.h"


class World
{
	private:
		std::unordered_map<ChunkCoord, Chunk, ChunkCoordHash> m_chunkMap;
		ChunkLoader chunkLoader;
		TileDefinitionRegistry tileDefinitionRegistry;

		void refreshTileVisual(Tile* tile, const Vector2& coord);

	public:
		World();
		~World();

		void addChunk(const std::string& chunkPath);
		std::unordered_map<ChunkCoord, Chunk, ChunkCoordHash>& chunks();
		const std::unordered_map<ChunkCoord, Chunk, ChunkCoordHash>& chunks() const;

		Tile* tileAt(const Vector2& selectedTile);

		void refreshTilesAround(Tile* tile, const Vector2& selectedTile);

};
