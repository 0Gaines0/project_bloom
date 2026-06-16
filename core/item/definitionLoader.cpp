#include "definitionLoader.h"
#include "itemDefinition.h"
#include "itemDefinitionRegistry.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <nlohmann/json.hpp>
#include <string>
#include "itemConstants.h"


DefinitionLoader::DefinitionLoader()
{
	this->itemTypeMap = {
		{ itemNameConstants::SEED_STR, ItemType::Seed},
		{ itemNameConstants::CROP_STR, ItemType::Crop },
		{ itemNameConstants::TOOL_STR, ItemType::Tool }
	};
}

void DefinitionLoader::loadItemDefinitions(ItemDefinitionRegistry& itemDefinitionRegistry, const std::string& definitionsPath)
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
		const std::string plantId = definition[itemDefinitionKeyConstants::PLANT_ID].get<std::string>();
		int tilesetIndex = definition[itemDefinitionKeyConstants::TILESET_INDEX].get<int>();

		ItemDefinition currItem(itemId, name, displayName, type, maxStack, spriteKey, plantId,tilesetIndex);

		itemDefinitionRegistry.registerItemDefinition(currItem);

	}
}

ItemType DefinitionLoader::fetchItemType(const std::string& itemType)
{
	auto it = this->itemTypeMap.find(itemType);
	if(it != this->itemTypeMap.end())
	{
		return it->second;
	}
	std::cout << "NO ITEM TYPE FOR INPUT: " << itemType << std::endl;
	return ItemType::None; 

}


void DefinitionLoader::loadPlantDefinitions(PlantDefinitionRegistry& plantDefinitionRegistry, const std::string& definitionsPath)
{
	std::ifstream streamJson(definitionsPath);
	std::stringstream buffer;
	buffer << streamJson.rdbuf();

	auto definitionsJson =
	nlohmann::json::parse(buffer.str());

	for (const auto& item : definitionsJson.items())
	{
		const std::string plantId = item.key();
		const auto& definition = item.value();

		const std::string displayName =
			definition[
				plantDefinitionKeyConstants::DISPLAY_NAME
			].get<std::string>();

		const std::string animationKey =
			definition[
				plantDefinitionKeyConstants::ANIMATION_KEY
			].get<std::string>();

			int growthTier =
				definition[
					plantDefinitionKeyConstants::GROWTH_TIER
				].get<int>();

			int finalStage =
				definition[
					plantDefinitionKeyConstants::FINAL_STAGE
				].get<int>();

			float timePerStage =
				definition[
					plantDefinitionKeyConstants::TIME_PER_STAGE
				].get<float>();

			const std::string harvestItemId =
				definition[
					plantDefinitionKeyConstants::HARVEST_ITEM_ID
				].get<std::string>();

			int harvestAmount =
				definition[
					plantDefinitionKeyConstants::HARVEST_AMOUNT
				].get<int>();

			std::string seedItemId = definition[
				plantDefinitionKeyConstants::SEED_ITEM_ID
			].get<std::string>();
			int seedReturnAmount = definition[plantDefinitionKeyConstants::SEED_RETURN_AMOUNT].get<int>();

			PlantDefinition currentPlant(
				plantId,
				displayName,
				animationKey,
				harvestItemId,
				growthTier,
				finalStage,
				harvestAmount,
				timePerStage,
				seedItemId,
				seedReturnAmount
			);

			plantDefinitionRegistry.registerPlantDefinition(
				currentPlant
			);
	}
}


