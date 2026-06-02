#pragma once

#include <string>
#include <unordered_map>
#include "itemDefinition.h"
#include "itemDefinitionRegistry.h"
#include "plantDefinitionRegistry.h"

class DefinitionLoader
{
	private:
		std::unordered_map<std::string,ItemType> itemTypeMap;
		ItemType fetchItemType(const std::string& itemType);

	public:
		DefinitionLoader();

		void loadItemDefinitions(ItemDefinitionRegistry& itemRegistry, const std::string& definitionsPath);

		void loadPlantDefinitions(PlantDefinitionRegistry& plantRegistry, const std::string& definitionsPath);
};
