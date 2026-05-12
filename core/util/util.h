
#pragma once

#include "../arthmitic/vector2.h"

namespace util
{
	Vector2 tileToWorld(const Vector2& tile);

	Vector2 tileToWorldCenter(const Vector2& tile);

	Vector2 worldToTile(const Vector2& worldPos);


}
