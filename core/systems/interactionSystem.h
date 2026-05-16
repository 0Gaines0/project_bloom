#pragma once

#include "../components/cInput.h"
#include "../arthmitic/vector2.h"
#include "../world/world.h"
#include "../managers/entityManager.h"


class InteractionSystem
{
	private:
		bool tryTill(const Vector2& selectedTile, World& world);
		bool tryPickUp(const Vector2& selectedTile, EntityManager& manager);
	public:
		InteractionSystem();

		void update(CInput& input, const Vector2& selectedTile, World& world, EntityManager& manager);
};
