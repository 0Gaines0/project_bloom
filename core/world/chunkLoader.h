#pragma once
#include "tileDefinitionRegistry.h"
#include "tileDefinitionLoader.h"
#include "chunk.h"
#include <vector>

class ChunkLoader
{
	private:
		TileDefinitionLoader tileDefinitionLoader;

		int weightedRandom(const std::vector<int>& values, const std::vector<int>& weights);

		int fetchTileIndex(int tileId);


		std::vector<Tile>& loadTiles();
	public:
		ChunkLoader(TileDefinitionRegistry& tileDefinitionRegistry);
		~ChunkLoader();

		Chunk loadChunk(const TileDefinitionRegistry& tileDefinitionRegistry, const std::string& chunkPath);
};
