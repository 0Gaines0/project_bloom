#pragma once
#include "tileDefinitionRegistry.h"
#include "worldEnums.h"
#include <string>
#include <unordered_map>

class TileDefinitionLoader
{
	private:
		std::unordered_map<std::string, TileType> tileTypeMap;

		TileType fetchTileType(const std::string& typeStr);
	public:
		TileDefinitionLoader();
		~TileDefinitionLoader();

		void loadTileDefinitions(TileDefinitionRegistry& definitionRegistry, const std::string& definitionsPath);

};
