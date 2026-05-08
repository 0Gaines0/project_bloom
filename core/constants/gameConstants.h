#pragma once

#include <string>

namespace animationConstants
{
	const std::string PLAYER_IDLE = "PLAYER_IDLE";
}

namespace characterConstants
{
	constexpr float PLAYER_SCALE = 2.0f;
}

namespace actionConstants
{
	const std::string CLOSE_GAME_ACT = "CLOSE_GAME";
	const std::string START_ACT = "START";
	const std::string END_ACT = "END";
	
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







