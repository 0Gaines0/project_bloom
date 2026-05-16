#pragma once

#include "../components/cInput.h"
#include "../arthmitic/vector2.h"
#include "../world/world.h"
#include "../managers/entityManager.h"
#include <memory>


class InteractionSystem
{
	private:
		bool tryTill(const Vector2& selectedTile, World& world);
		bool tryPickUp(const Vector2& selectedTile, EntityManager& manager, std::shared_ptr<Entity> actor);

		void resetInteract(CInput& input);
	public:
		InteractionSystem();

		void update(CInput& input, const Vector2& selectedTile, World& world, EntityManager& manager,std::shared_ptr<Entity> actor);
};
