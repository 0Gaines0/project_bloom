#pragma once
#include "tileDefinitionRegistry.h"
#include "tileDefinitionLoader.h"
#include "chunk.h"
#include <vector>

class ChunkLoader
{
	private:
		TileDefinitionRegistry tileDefinitionRegistry;
		TileDefinitionLoader tileDefinitionLoader;

		int weightedRandom(const std::vector<int>& values, const std::vector<int>& weights);

		int fetchTileIndex(int tileId);


		std::vector<Tile>& loadTiles();
	public:
		ChunkLoader();
		~ChunkLoader();

		Chunk loadChunk(const std::string& chunkPath);
};
