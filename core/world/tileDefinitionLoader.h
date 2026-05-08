#pragma once
#include "tileDefinitionRegistry.h"
#include "worldEnums.h"
#include <string>
#include <unordered_map>

class TileDefinitionLoader
{
	private:
		std::unordered_map<std::string, TileType> tileTypeMap;
		std::unordered_map<std::string, GrowthState> growthStateMap;

		TileType fetchTileType(const std::string& typeStr);
		GrowthState fetchGrowthState(const std::string& typeStr);
	public:
		TileDefinitionLoader();
		~TileDefinitionLoader();

		void loadTileDefinitions(TileDefinitionRegistry& definitionRegistry, const std::string& definitionsPath);

};
