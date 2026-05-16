#pragma once
#include "../components/cInventory.h"
#include "SFML/Graphics/RenderWindow.hpp"
#include "../item/itemDefinitionRegistry.h"
#include "../resources/assets.h"

class InventorySystem
{

	public:
		InventorySystem();

		void draw(sf::RenderWindow& win, CInventory& playerInventory, const ItemDefinitionRegistry& itemRegistry, Assets& asset);

};
