#include "interactionSystem.h"
#include <iostream>

InteractionSystem::InteractionSystem()
{}

void InteractionSystem::update(CInput& input, const Vector2& selectedTile, World& world)
{
	if (input.interactPressed)
	{
		auto* tile = world.tileAt(selectedTile);
		if (tile && tile->tillable() && !tile->tilled())
		{
			tile->setTilled(true);
			world.refreshTilesAround(tile, selectedTile);
		}
		input.interactPressed = false;
	}
}


