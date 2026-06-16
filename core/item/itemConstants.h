#pragma once
#include <string>

namespace plantDefinitionKeyConstants
{
	const std::string DISPLAY_NAME   = "displayName";
	const std::string ANIMATION_KEY = "animationKey";
	const std::string GROWTH_TIER   = "growthTier";
	const std::string FINAL_STAGE   = "finalStage";
	const std::string TIME_PER_STAGE = "timePerStage";
	const std::string HARVEST_ITEM_ID = "harvestItemId";
	const std::string HARVEST_AMOUNT = "harvestAmount";
	const std::string SEED_ITEM_ID = "seedItemId";
	const std::string SEED_RETURN_AMOUNT = "seedReturnAmount";
}

namespace itemDefinitionKeyConstants
{
	const std::string NAME = "name";
	const std::string DISPLAY_NAME = "display_name";
	const std::string TYPE = "type";
	const std::string MAX_STACK = "maxStack";
	const std::string TILESET_INDEX = "tilesetIndex";
	const std::string SPRITE_KEY = "spriteKey";
	const std::string PLANT_ID = "plantId";

};

namespace itemNameConstants
{
	const std::string SEED_STR = "seed";
	const std::string CROP_STR = "crop";
	const std::string TOOL_STR = "tool";


	const std::string CARROT_SEED = "carrot_seed";
	const std::string CARROT_CROP = "carrot_crop";
}


namespace itemDefinitionConstants
{
	const std::string PATH = "assets/definitions/item_definitions.json";
}

namespace plantDefinitionConstants {
	const std::string PATH = "assets/definitions/plant_definitions.json";
}

