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
		bool walkable = definition[DefinitionJsonStr::WALKABLE].get<bool>();
		bool tillable = definition[DefinitionJsonStr::TILLABLE].get<bool>();
		bool buildable = definition[DefinitionJsonStr::BUILDABLE].get<bool>();
		bool blocksMovement = definition[DefinitionJsonStr::BLOCKS_MOVEMENT].get<bool>();
		bool blocksPlacement = definition[DefinitionJsonStr::BLOCKS_PLACEMENT].get<bool>();
		bool plantable = definition[DefinitionJsonStr::PLANTABLE].get<bool>();
		int tilesetIndex = std::stoi(definition[DefinitionJsonStr::TILESET_INDEX].get<std::string>());
		TileDefinition tileDefinition(tileId, type, walkable, tillable, buildable, blocksMovement, blocksPlacement, plantable, tilesetIndex);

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


