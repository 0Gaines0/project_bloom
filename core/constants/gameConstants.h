#pragma once

#include <string>

namespace animationConstants
{
	const std::string PLAYER_IDLE = "PLAYER_IDLE";
}

namespace characterConstants
{
	constexpr float PLAYER_SCALE = 2.0f;
	constexpr float PLAYER_MOVE_SPEED = 1.5f;
}

namespace actionConstants
{
	const std::string CLOSE_GAME_ACT = "CLOSE_GAME";
	const std::string START_ACT = "START";
	const std::string END_ACT = "END";
	
}

namespace tileConstants
{
	const std::string TILESET_TEXTURE = "TEST_TILESET";
	constexpr int PLATFORM_TILESET_SIZE = 16;
}

namespace entityTypeConstants {
const std::string PLAYER_ENTITY_TYPE = "PLAYER";
}





