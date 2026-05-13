#include "chunkLoader.h"
#include "chunk.h"
#include "worldEnums.h"
#include <algorithm>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <vector>
#include <filesystem>
#include "../constants/gameConstants.h"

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
	if (tileId == tileConstants::GRASS_A_DEFAULT)
	{
		tileId = this->weightedRandom(tileConstants::GRASS_A_VARIANTS, tileConstants::GRASS_A_DISTRIBUTION);
	}
	else if (tileId == tileConstants::GRASS_B_DEFAULT)
	{
		tileId = this->weightedRandom(tileConstants::GRASS_B_VARIANTS, tileConstants::GRASS_B_DISTRIBUTION);
	}

	auto* tileDefinition = this->tileDefinitionRegistry.definitionFromId(tileId);

	if (!tileDefinition)
	{
		std::cout << "NO TILE DEFINITION FOR ID: " << tileId << std::endl;
		continue;
	}

	Tile tile(tileDefinition);
	tiles.push_back(tile);
}

	return Chunk(ChunkConstants::HEIGHT, ChunkConstants::WIDTH, Vector2(chunkX, chunkY), std::move(tiles));

}

int ChunkLoader::weightedRandom(const std::vector<int>& values,
                                const std::vector<int>& weights)
{
	int totalWeight = 0;

	for (int weight : weights)
	{
		totalWeight += weight;
	}

	int randomValue = rand() % totalWeight;

	int cumulativeWeight = 0;

	for (size_t i = 0; i < values.size(); i++)
	{
		cumulativeWeight += weights[i];

		if (randomValue < cumulativeWeight)
		{
			return values[i];
		}
	}

	return values[0];
}
