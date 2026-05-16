#include "interactionSystem.h"
#include <iostream>
#include <memory>
#include "../components/cPickup.h"
#include "../components/cTransform.h"
#include "../util/util.h"
#include "../components/cInventory.h"

InteractionSystem::InteractionSystem()
{}

void InteractionSystem::update(CInput& input, const Vector2& selectedTile, World& world, EntityManager& manager, std::shared_ptr<Entity> actor)
{
	if (!input.interactPressed)
	{
		return;
	}

	if (tryPickUp(selectedTile, manager, actor))
	{
		this->resetInteract(input);
		return;
	}

	if (tryTill(selectedTile, world))
	{
		this->resetInteract(input);
		return;
	}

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

bool InteractionSystem::tryPickUp(const Vector2& selectedTile, EntityManager& manager, std::shared_ptr<Entity> actor)
{
	for (auto& e : manager.getEntitiesOfType<CPickup>())
	{
		CTransform& eTransform = e->getComponent<CTransform>();
		Vector2 entityTile = util::worldToTile(eTransform.position);

		if (selectedTile == entityTile)
		{
			CPickup& ePickup = e->getComponent<CPickup>();
			CInventory& playerInventory = actor->getComponent<CInventory>(); 
			playerInventory.items[ePickup.itemId] += ePickup.quantity;

			bool alreadyInHotbar =
			std::find(
				playerInventory.hotbarSlots.begin(),
				playerInventory.hotbarSlots.end(),
				ePickup.itemId
			) != playerInventory.hotbarSlots.end();

			if (!alreadyInHotbar)
			{
				for (std::string& slot : playerInventory.hotbarSlots)
				{
					if (slot.empty())
					{
						slot = ePickup.itemId;
						break;
					}
				}
			}
			
			e->deactivate();

			return true;
		}
	}

	return false;
}


void InteractionSystem::resetInteract(CInput& input)
{
	input.interactPressed = false;
}
