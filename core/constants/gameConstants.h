#pragma once

#include <string>

namespace movementConstants
{
	constexpr float PLAYER_MOVE_SPEED = 140.0f;
};

namespace animationConstants
{
	const std::string PLAYER_IDLE = "PLAYER_IDLE";
	const std::string PLAYER_WALK = "PLAYER_WALK";
}

namespace textureConstants {
	const std::string PLAYER_SHADOW = "PLAYER_SHADOW";
	constexpr int PLAYER_SHADOW_OFFSET_X = -24;
	constexpr float PLAYER_SHADOW_ALPHA = .65;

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
	
}

namespace tileConstants
{
	const std::string TILESET_TEXTURE = "TILESET";
	constexpr int TILE_SIZE = 64;
}

namespace entityTypeConstants {
const std::string PLAYER_ENTITY_TYPE = "PLAYER";
}

namespace sceneConstants {
	const std::string TEST_SCENE = "TEST_SCENE";
	const std::string GAME_SCENE = "GAME_SCENE";
}

namespace levelConstants {
	const std::string BASE_CHUNK_PATH = "assets/chunk/chunk_0_0.txt";
}







