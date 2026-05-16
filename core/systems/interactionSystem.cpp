#include "interactionSystem.h"
#include <iostream>
#include "../components/cPickup.h"
#include "../components/cTransform.h"
#include "../util/util.h"

InteractionSystem::InteractionSystem()
{}

void InteractionSystem::update(CInput& input, const Vector2& selectedTile, World& world, EntityManager& manager)
{
	if (!input.interactPressed)
	{
		return;
	}

	if (tryPickUp(selectedTile, manager))
	{
		return;
	}

	if (tryTill(selectedTile, world))
	{
		return;
	}

	input.interactPressed = false;
}

bool InteractionSystem::tryTill(const Vector2& selectedTile, World& world)
{
	auto* tile = world.tileAt(selectedTile);
	if (tile && tile->tillable() && !tile->tilled())
	{
		tile->setTilled(true);
		world.refreshTilesArea(selectedTile);
		return true;
	}
	return false;
}

bool InteractionSystem::tryPickUp(const Vector2& selectedTile, EntityManager& manager)
{
	for (auto& e : manager.getEntitiesOfType<CPickup>())
	{
		CTransform& eTransform = e->getComponent<CTransform>();
		Vector2 entityTile = util::worldToTile(eTransform.position);

		if (selectedTile == entityTile)
		{
			std::cout << "ITEM FOUND" << std::endl;
			return true;
		}
	}

	return false;
}
