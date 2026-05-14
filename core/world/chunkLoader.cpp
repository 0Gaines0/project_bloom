#include "chunkLoader.h"
#include "chunk.h"
#include "tileDefinitionRegistry.h"
#include "worldEnums.h"
#include <algorithm>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <filesystem>
#include "../constants/gameConstants.h"

ChunkLoader::ChunkLoader(TileDefinitionRegistry& tileDefinitionRegistry)
{
	this->tileDefinitionLoader.loadTileDefinitions(tileDefinitionRegistry, FilePaths::TILE_DEFINITIONS_PATH);
}

ChunkLoader::~ChunkLoader()
{}

Chunk ChunkLoader::loadChunk(const TileDefinitionRegistry& tileDefinitionRegistry, const std::string& chunkPath)
{
	std::ifstream file(chunkPath);
	std::string fileName = std::filesystem::path(chunkPath).stem().string();

	int chunkX = 0;
	int chunkY = 0;

	sscanf(fileName.c_str(), "chunk_%d_%d", &chunkX, &chunkY);

	if (!file)
	{
		std::cout << "UNABLE TO OPEN FILE PATH: " << chunkPath << std::endl;
		return Chunk(ChunkConstants::WIDTH, ChunkConstants::HEIGHT, Vector2(chunkX, chunkY), {});
	}
	
	std::vector<Tile> tiles;
	std::string line;

	while (std::getline(file, line))
	{
		std::stringstream ss(line);
		std::string token;

		while (std::getline(ss, token, ','))
		{
			if (token.empty())
			{
				continue;
			}

			int tileId = std::stoi(token);

			tileId = this->fetchTileIndex(tileId);

			auto* tileDefinition = tileDefinitionRegistry.definitionFromId(tileId);

			if (!tileDefinition)
			{
				std::cout << "NO TILE DEFINITION FOR ID: "
				          << tileId << std::endl;
				continue;
			}
			Tile tile(tileDefinition);
			tiles.push_back(tile);

		}
	}

	return Chunk(ChunkConstants::WIDTH, ChunkConstants::HEIGHT, Vector2(chunkX,chunkY), std::move(tiles));

}


int ChunkLoader::fetchTileIndex(int tileId)
{
	int resultId = tileId;
	if (tileId == tileConstants::GRASS_A_DEFAULT)
	{
		resultId = this->weightedRandom(tileConstants::GRASS_A_VARIANTS, tileConstants::GRASS_A_DISTRIBUTION);
	}
	else if (tileId == tileConstants::GRASS_B_DEFAULT)
	{
		resultId = this->weightedRandom(tileConstants::GRASS_B_VARIANTS, tileConstants::GRASS_B_DISTRIBUTION);
	}
	else if (tileId == tileConstants::DIRT_A_DEFAULT)
	{
		resultId = this->weightedRandom(tileConstants::DIRT_A_VARIANTS, tileConstants::DIRT_A_DISTRIBUTION);
	}
	else if (tileId == tileConstants::DIRT_B_DEFAULT)
	{
		resultId = this->weightedRandom(tileConstants::DIRT_B_VARIANTS, tileConstants::DIRT_B_DISTRIBUTION);
	}
	return resultId;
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
