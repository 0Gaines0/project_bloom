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

		std::vector<Tile>& loadTiles();
	public:
		ChunkLoader();
		~ChunkLoader();

		Chunk loadChunk(const std::string& chunkPath);
};
