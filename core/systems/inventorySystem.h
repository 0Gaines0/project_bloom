#pragma once
#include "../components/cInventory.h"
#include "SFML/Graphics/RenderWindow.hpp"
#include "../item/itemDefinitionRegistry.h"
#include "../resources/assets.h"
#include "../components/cEquippedItem.h"

class InventorySystem
{
	private:
		

	public:
		InventorySystem();

		void draw(sf::RenderWindow& win, const ItemDefinitionRegistry& itemRegistry, Assets& assets, CInventory& inventory, CEquippedItem& equippedItem);

};
