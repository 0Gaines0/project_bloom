#include "inventorySystem.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Vector2.hpp>
#include <iostream>
#include <string>
#include "../constants/windowConstants.h"
#include "SFML/Graphics/RectangleShape.hpp"

InventorySystem::InventorySystem()
{
}

void InventorySystem::draw(sf::RenderWindow& win, CInventory& playerInventory, const ItemDefinitionRegistry& itemRegistry, Assets& assets)
{
	const int slotCount = 8;
	const float slotSize = 32.f;
	const float slotGap = 8.f;

	const float totalWidth = (slotCount * slotSize) + ((slotCount - 1) * slotGap);

	const float startX = (WINDOW_WIDTH / 2.f) - (totalWidth / 2.f);
	const float y = WINDOW_HEIGHT - slotSize - 16.f;

	sf::RectangleShape slot;

	slot.setSize(sf::Vector2f(slotSize, slotSize));
	slot.setFillColor(sf::Color(80,80,80));
	slot.setOutlineColor(sf::Color(180,180,180));
	slot.setOutlineThickness(1.f);

	for (int i = 0; i < slotCount; i++)
	{
		float x = startX + i * (slotSize + slotGap);
		slot.setPosition(x, y);
		
		win.draw(slot);

		std::string itemId = playerInventory.hotbarSlots[i];
		if (!itemId.empty() && playerInventory.items[itemId] > 0)
		{
			const ItemDefinition* itemDef = itemRegistry.definitionFromId(std::stoi(itemId));

			if (itemDef)
			{
				std::cout << "TEST" << std::endl;
				auto* texture = assets.getTexture(itemDef->spriteKey()).get();
				sf::Sprite icon;
				icon.setTexture(*texture);

				icon.setPosition(x,y);
				win.draw(icon);
				
			}
		}
	}
}
