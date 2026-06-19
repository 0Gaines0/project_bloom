#pragma once

#include <string>
#include <vector>


namespace towerConstants {
	constexpr float WEAPON_Y_OFFSET = -8.f;
	constexpr float WEAPON_ROTATION_OFFSET = 90.0f;
}


namespace sfxConstants {

	const std::string PLAYER_WALK_GRASS = "PLAYER_WALK_GRASS";
	const std::string PICK_UP_ITEM = "PICK_UP_ITEM";
	const std::string TILLING_DIRT = "TILLING_DIRT";
	const std::string PLANTING_SEED = "PLANTING_SEED";
	const std::string HARVEST_PLANT = "HARVEST_PLANT";
}

namespace interactionConstants {
	constexpr float TILLING_DURATION = .1;
	constexpr float HARVESTING_DURATION = .2;
	constexpr float PLANTING_DURATION = .3;
}

namespace movementConstants
{
	constexpr float PLAYER_MOVE_SPEED = 140.0f;
};

namespace animationConstants
{
	const std::string PLAYER_IDLE = "PLAYER_IDLE";
	const std::string PLAYER_WALK = "PLAYER_WALK";
	const std::string MOUSE_HOVER = "MOUSE_HOVER";
	const std::string CARROT_GROWTH = "CARROT_GROWTH";
	const std::string CARROT_SEED = "CARROT_SEED";
	const std::string CARROT_CROP = "CARROT_CROP";
	const std::string HOE_TOOL = "HOE_TOOL";
	const std::string DIRT_PARTICLE ="DIRT_PARTICLE";
	const std::string HARVEST_CARROT_PARTICLE = "HARVEST_CARROT_PARTICLE";
	const std::string PLANT_PARTICLE = "PLANT_PARTICLE";
	const std::string TOWER_BASE = "TOWER_BASE";
	const std::string TOWER_WEAPON = "TOWER_WEAPON";
	const std::string SLIME_DOWN = "SLIME_DOWN";
	const std::string PROJECTILE_IN_MOTION = "PROJECTILE_IN_MOTION";
	const std::string PROJECTILE_IMPACT = "PROJECTILE_IMPACT";
}

namespace fontContants
{
	const std::string HOTBAR_UI_FONT = "HOTBAR_UI_FONT";
}

namespace textureConstants {
	const std::string PLAYER_SHADOW = "PLAYER_SHADOW";
	constexpr int PLAYER_SHADOW_OFFSET_X = -24;
	constexpr float PLAYER_SHADOW_ALPHA = .65;
}

namespace plantConstants {
	const std::string CARROT = "CARROT";
	constexpr float Y_COORD_DRAW_OFFSET = -10;

}

namespace itemConstants {
	const std::string CARROT_SEED_ID = "0";
	const std::string HOE_TOOL_ID = "2";
}

namespace hotbarConstants {
	constexpr int TOTAL_SLOT_COUNT = 8;

}

namespace characterConstants
{
	constexpr float PLAYER_SCALE = 1.5f;
}

namespace actionConstants
{
	const std::string CLOSE_GAME_ACT = "CLOSE_GAME";
	const std::string START_ACT = "START";
	const std::string END_ACT = "END";
	const std::string MOVE_UP_ACT = "MOVE_UP";
	const std::string MOVE_DOWN_ACT = "MOVE_DOWN";
	const std::string MOVE_LEFT_ACT = "MOVE_LEFT";
	const std::string MOVE_RIGHT_ACT = "MOVE_RIGHT";
	const std::string SELECT_ACT = "SELECT_ACT";
	const std::string INTERACTION_ACT = "INTERACTION_ACT";	

	const std::string SCROLL_WHEEL_UP_ACT = "SCROLL_WHEEL_UP_ACT";
	const std::string SCROLL_WHEEL_DOWN_ACT = "SCROLL_WHEEL_DOWN_ACT";
}


namespace entityTypeConstants {
const std::string PLAYER_ENTITY_TYPE = "PLAYER";
const std::string MOUSE_ENTITY_TYPE = "MOUSE";
const std::string PLANT_ENTITY_TYPE = "PLANT";
const std::string SEED_ENTITY_TYPE = "SEED";
const std::string CROP_ENTITY_TYPE = "CROP";
const std::string TOOL_ENTITY_TYPE = "TOOL";
const std::string PARTICLE_ENTITY_TYPE = "PARTICLE";
const std::string TOWER_ENTITY_TYPE = "TOWER";
const std::string TOWER_WEAPON_ENTITY_TYPE = "TOWER_WEAPON";
const std::string ENEMY_ENTITY_TYPE = "ENEMY";
const std::string PROJECTILE_ENTITY_TYPE = "PROJECTILE";
const std::string PROJECTILE_EXPLOSION_ENTITY_TYPE = "PROJECTILE_EXPLOSION";
}

namespace sceneConstants {
	const std::string TEST_SCENE = "TEST_SCENE";
	const std::string GAME_SCENE = "GAME_SCENE";
}

namespace levelConstants {
	const std::string BASE_CHUNK_PATH = "assets/chunk/chunk_0_0.txt";
}


namespace engineConstants
{
	constexpr int MOUSE_EVENT_OFFSET = 1000;
}


namespace tileMaskConstants
{
	constexpr int TOP    = 1; 
	constexpr int RIGHT  = 2; 
	constexpr int BOTTOM_AND_LEFT = 3;
	constexpr int BOTTOM = 4; 
	constexpr int TOP_AND_BOTTOM = 5;
	constexpr int TOP_AND_LEFT = 6;
	constexpr int TOP_AND_LEFT_AND_BOTTOM = 7;
	constexpr int LEFT   = 8; 
	constexpr int BOTTOM_AND_RIGHT = 9;
	constexpr int RIGHT_AND_LEFT = 10;
	constexpr int TOP_AND_RIGHT = 12;
	constexpr int ALL_CARDINAL_SIDES = 15;


	constexpr int TOP_LEFT     = 16;  
	constexpr int TOP_RIGHT    = 32;  
	constexpr int BOTTOM_CORNERS = 48;
	constexpr int BOTTOM_RIGHT = 64;  
	constexpr int TOP_LEFT_AND_BOTTOM_LEFT = 96;
	const int TOP_AND_BOTTOM_LEFT_AND_BOTTOM_RIGHT = 112;
	constexpr int BOTTOM_LEFT  = 128; 
	constexpr int TOP_CORNERS = 192;
	constexpr int TOP_RIGHT_AND_BOTTOM_RIGHT = 144;
	constexpr int ALL_CORNERS = 240;
	constexpr int ALL_SIDES = 255;
}

namespace tileConstants
{
	const std::string TILESET_TEXTURE = "TILESET";
	constexpr int TILE_SIZE = 32;
	
	constexpr int GRASS_A_DEFAULT = 0;
	const std::vector<int> GRASS_A_VARIANTS = {0,1,2,3,4};
	const std::vector<int> GRASS_A_DISTRIBUTION = {45,25,15,10,5};
	
	constexpr int GRASS_B_DEFAULT = 5;
	const std::vector<int> GRASS_B_VARIANTS = {5,6,7,8,9};
	const std::vector<int> GRASS_B_DISTRIBUTION = {45,25,15,10,5};

	constexpr int DIRT_A_DEFAULT = 10;
	const std::vector<int> DIRT_A_VARIANTS = {10,11,12,13,14};
	const std::vector<int> DIRT_A_DISTRIBUTION = {45,25,15,10,5};

	constexpr int DIRT_B_DEFAULT = 15;
	const std::vector<int> DIRT_B_VARIANTS = {15,16,17,18,19};
	const std::vector<int> DIRT_B_DISTRIBUTION = {45,25,15,10,5};


	constexpr int TILLED_SOIL_A_DEFAULT = 36;
	constexpr int TILLED_SOIL_B_DEFAULT = 41;


	constexpr int GRASS_TILLED_TOP_A = 37;
	constexpr int GRASS_TILLED_RIGHT_A = 38;
	constexpr int GRASS_TILLED_BOTTOM_A = 39;
	constexpr int GRASS_TILLED_LEFT_A = 40;
	
	constexpr int GRASS_TILLED_TOP_B = 42;
	constexpr int GRASS_TILLED_RIGHT_B = 43;
	constexpr int GRASS_TILLED_BOTTOM_B = 44;
	constexpr int GRASS_TILLED_LEFT_B = 45;

	constexpr int GRASS_TILLED_TOP_LEFT_A = 46;
	constexpr int GRASS_TILLED_TOP_RIGHT_A = 47;
	constexpr int GRASS_TILLED_BOTTOM_RIGHT_A = 48;
	constexpr int GRASS_TILLED_BOTTOM_LEFT_A = 49;

	constexpr int GRASS_TILLED_TOP_LEFT_B = 50;
	constexpr int GRASS_TILLED_TOP_RIGHT_B = 51;
	constexpr int GRASS_TILLED_BOTTOM_RIGHT_B = 52;
	constexpr int GRASS_TILLED_BOTTOM_LEFT_B = 53;

	constexpr int GRASS_TILLED_TOP_BOTTOM_A = 54;
	constexpr int GRASS_TILLED_TOP_BOTTOM_B = 55;
	constexpr int GRASS_TILLED_TOP_AND_RIGHT_A = 56;
	constexpr int GRASS_TILLED_TOP_AND_RIGHT_B = 57;

	constexpr int GRASS_TILLED_BOTTOM_AND_LEFT_A = 58;
	constexpr int GRASS_TILLED_BOTTOM_AND_LEFT_B = 59;

	constexpr int GRASS_TILLED_BOTTOM_AND_RIGHT_A = 60;
	constexpr int GRASS_TILLED_BOTTOM_AND_RIGHT_B = 61;

	constexpr int GRASS_TILLED_TOP_AND_LEFT_A = 62;
	constexpr int GRASS_TILLED_TOP_AND_LEFT_B = 63;

	constexpr int GRASS_TILLED_TOP_LEFT_AND_BOTTOM_LEFT_A = 64;
	constexpr int GRASS_TILLED_TOP_LEFT_AND_BOTTOM_LEFT_B = 65;
	constexpr int GRASS_TILLED_TOP_RIGHT_AND_BOTTOM_RIGHT_A = 66;
	constexpr int GRASS_TILLED_TOP_RIGHT_AND_BOTTOM_RIGHT_B = 67;


	constexpr int GRASS_TILLED_RIGHT_AND_LEFT_A = 68;
	constexpr int GRASS_TILLED_RIGHT_AND_LEFT_B = 69;
	constexpr int GRASS_TILLED_TOP_AND_LEFT_AND_BOTTOM_A = 70;
	constexpr int GRASS_TILLED_TOP_AND_LEFT_AND_BOTTOM_B = 71;
	constexpr int GRASS_TILLED_ALL_SIDES_A  = 72;
	constexpr int GRASS_TILLED_ALL_SIDES_B = 73;

	constexpr int TOP_AND_BOTTOM_LEFT_AND_BOTTOM_RIGHT_A = 74;
	constexpr int TOP_AND_BOTTOM_LEFT_AND_BOTTOM_RIGHT_B = 75;

	constexpr int ALL_CORNERS_A = 76;
	constexpr int ALL_CORNERS_B = 77;

	constexpr int BOTTOM_CORNERS_A = 78;
	constexpr int BOTTOM_CORNERS_B = 79;

	constexpr int TOP_CORNERS_A = 80;
	constexpr int TOP_CORNERS_B = 81;
}







