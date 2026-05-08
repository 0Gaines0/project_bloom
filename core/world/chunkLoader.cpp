#include "chunkLoader.h"
#include "chunk.h"
#include "worldEnums.h"
#include <algorithm>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <vector>
#include <filesystem>

ChunkLoader::ChunkLoader()
{
	this->tileDefinitionLoader.loadTileDefinitions(this->tileDefinitionRegistry, FilePaths::TILE_DEFINITIONS_PATH);
}

ChunkLoader::~ChunkLoader()
{}

Chunk ChunkLoader::loadChunk(const std::string& chunkPath)
{
	std::ifstream file(chunkPath);
	std::string fileName = std::filesystem::path(chunkPath).stem().string();
	int chunkX = 0;
	int chunkY = 0;
	sscanf(fileName.c_str(), "chunk_%d_%d", &chunkX, &chunkY);
	if (!file)
	{
		std::cout << "UNABLE TO OPEN FILE PATH: " << chunkPath << std::endl;
	}

	std::vector<Tile> tiles;
	char currentCharacter;
	
	while (file.get(currentCharacter))
{
	if (currentCharacter == ',' ||
		currentCharacter == '\n' ||
		currentCharacter == '\r' ||
		currentCharacter == ' ')
	{
		continue;
	}

	int tileId = currentCharacter - '0';

	auto* tileDefinition = this->tileDefinitionRegistry.definitionFromId(tileId);

	if (!tileDefinition)
	{
		std::cout << "NO TILE DEFINITION FOR ID: " << tileId << std::endl;
		continue;
	}

	Tile tile(tileDefinition, tileDefinition->growthState());
	tiles.push_back(tile);
}

	return Chunk(ChunkConstants::HEIGHT, ChunkConstants::WIDTH, Vector2(chunkX, chunkY), std::move(tiles));

}
