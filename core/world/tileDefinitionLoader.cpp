#include "tileDefinitionLoader.h"
#include "worldEnums.h"
#include <fstream>
#include <iostream>
#include <nlohmann/json_fwd.hpp>
#include <sstream>
#include <nlohmann/json.hpp>
#include <string>

TileDefinitionLoader::TileDefinitionLoader()
{
	this->tileTypeMap = {
		{ TileStrConstants::GRASS, TileType::DEFAULT_GRASS },
		{ TileStrConstants::DIRT,  TileType::DEFAULT_DIRT  },
		{ TileStrConstants::STONE, TileType::DEFAULT_STONE },
		{ TileStrConstants::EMPTY, TileType::EMPTY         }
	};

	this->growthStateMap = {
		{TileStrConstants::ALIVE, GrowthState::ALIVE},
		{TileStrConstants::DEAD, GrowthState::DEAD}
	};


}

TileDefinitionLoader::~TileDefinitionLoader()
{
}

void TileDefinitionLoader::loadTileDefinitions(TileDefinitionRegistry& definitionRegistry, const std::string& definitionsPath)
{
	std::ifstream streamJson(definitionsPath);
	std::stringstream buffer;
	buffer << streamJson.rdbuf();

	auto definitionsJson = nlohmann::json::parse(buffer.str());

	for (const auto& item : definitionsJson.items())
	{
		int tileId = std::stoi(item.key());
		const auto& definition = item.value();

		TileType type = this->fetchTileType(definition[DefinitionJsonStr::TYPE].get<std::string>());
		GrowthState state = this->fetchGrowthState(definition[DefinitionJsonStr::GROWTH_STATE].get<std::string>());
		bool walkable = definition[DefinitionJsonStr::WALKABLE].get<bool>();
		bool restorable = definition[DefinitionJsonStr::RESTORABLE].get<bool>();
		int tilesetIndex = std::stoi(definition[DefinitionJsonStr::TILESET_INDEX].get<std::string>());
		TileDefinition tileDefinition(tileId, type, state, walkable, restorable, tilesetIndex);

		definitionRegistry.registerTileDefinition(tileDefinition);
	}
}

TileType TileDefinitionLoader::fetchTileType(const std::string& typeStr)
{
	auto it = this->tileTypeMap.find(typeStr);
	if (it != this->tileTypeMap.end())
	{
		return it->second;
	}

	std::cout << "NO TILE TYPE FOR INPUT: " << typeStr << std::endl;
	return TileType::EMPTY;
}

GrowthState TileDefinitionLoader::fetchGrowthState(const std::string& typeStr)
{
	auto it = this->growthStateMap.find(typeStr);

	if (it != this->growthStateMap.end())
	{
		return it->second;
	}

	std::cout << "NO GROWTH STATE FOR INPUT: " << typeStr << std::endl;
	return GrowthState::DEAD;
}

