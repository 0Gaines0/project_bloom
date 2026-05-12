#pragma once

#include "../components/cInput.h"
#include "../arthmitic/vector2.h"
#include "../world/world.h"

class InteractionSystem
{
	public:
		InteractionSystem();

		void update(CInput& input, const Vector2& selectedTile, World& world);
};
