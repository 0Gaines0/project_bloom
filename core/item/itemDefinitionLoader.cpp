#include "itemDefinitionLoader.h"
#include "itemDefinition.h"
#include "itemDefinitionRegistry.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <nlohmann/json.hpp>
#include <string>
#include "itemConstants.h"


ItemDefinitionLoader::ItemDefinitionLoader()
{
	this->itemTypeMap = {
		{ itemNameConstants::SEED_STR, ItemType::Seed}
	};
}

void ItemDefinitionLoader::loadItemDefinitions(ItemDefinitionRegistry& itemDefinitionRegistry, const std::string& definitionsPath)
{
	std::ifstream streamJson(definitionsPath);
	std::stringstream buffer;
	buffer << streamJson.rdbuf();

	auto definitionsJson = nlohmann::json::parse(buffer.str());

	for (const auto& item : definitionsJson.items())
	{
		int itemId = std::stoi(item.key());
		const auto& definition = item.value();

		const std::string name = definition[itemDefinitionKeyConstants::NAME].get<std::string>();
		const std::string displayName = definition[itemDefinitionKeyConstants::DISPLAY_NAME].get<std::string>();
		ItemType type = this->fetchItemType(definition[itemDefinitionKeyConstants::TYPE].get<std::string>());
		int maxStack = definition[itemDefinitionKeyConstants::MAX_STACK].get<int>();
		const std::string spriteKey = definition[itemDefinitionKeyConstants::SPRITE_KEY].get<std::string>();
		int tilesetIndex = definition[itemDefinitionKeyConstants::TILESET_INDEX].get<int>();

		ItemDefinition currItem(itemId, name, displayName, type, maxStack, spriteKey, tilesetIndex);

		itemDefinitionRegistry.registerItemDefinition(currItem);

	}
}

ItemType ItemDefinitionLoader::fetchItemType(const std::string& itemType)
{
	auto it = this->itemTypeMap.find(itemType);
	if(it != this->itemTypeMap.end())
	{
		return it->second;
	}
	std::cout << "NO ITEM TYPE FOR INPUT: " << itemType << std::endl;
	return ItemType::None; 

}
