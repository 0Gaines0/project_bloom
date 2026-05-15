#pragma once

#include <unordered_map>
#include "itemDefinition.h"
#include "itemDefinitionRegistry.h"

class ItemDefinitionLoader
{
	private:
		std::unordered_map<std::string,ItemType> itemTypeMap;
		ItemType fetchItemType(const std::string& itemType);

	public:
		ItemDefinitionLoader();

		void loadItemDefinitions(ItemDefinitionRegistry& itemRegistry, const std::string& definitionsPath);
};
