
#include "util.h"
#include "../constants/gameConstants.h"
#include <cmath>

Vector2 util::tileToWorld(const Vector2& tile)
{
	return Vector2(
		tile.x * tileConstants::TILE_SIZE,
		tile.y * tileConstants::TILE_SIZE
	);
}

Vector2 util::tileToWorldCenter(const Vector2& tile)
{
	const int tileSize = tileConstants::TILE_SIZE;	

	return Vector2(
			tile.x * tileSize + tileSize / 2.0f,
			tile.y * tileSize + tileSize / 2.0f
			);	
}

Vector2 util::worldToTile(const Vector2& worldPos)
{
	return Vector2(
		static_cast<int>(
			std::floor(worldPos.x / tileConstants::TILE_SIZE)
		),

		static_cast<int>(
			std::floor(worldPos.y / tileConstants::TILE_SIZE)
		)
	);
}

