#include "inventorySystem.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Vector2.hpp>
#include <iostream>
#include <string>
#include "../constants/windowConstants.h"
#include "SFML/Graphics/RectangleShape.hpp"
#include "../constants/gameConstants.h"
#include <SFML/Graphics/Text.hpp>

InventorySystem::InventorySystem()
{
}

void InventorySystem::draw(sf::RenderWindow& win, const ItemDefinitionRegistry& itemRegistry, Assets& assets, CInventory& playerInventory, CEquippedItem& equippedItem)
{
	const int slotCount = hotbarConstants::TOTAL_SLOT_COUNT;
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

		if (i == equippedItem.selectedSlot)
		{
			slot.setFillColor(sf::Color(95, 95, 95));
			slot.setOutlineColor(sf::Color(230, 220, 180));
			slot.setOutlineThickness(2.f);
		}
		else
		{
			slot.setFillColor(sf::Color(80, 80, 80));
			slot.setOutlineColor(sf::Color(180, 180, 180));
			slot.setOutlineThickness(1.f);
		}

		win.draw(slot);

		if (i >= playerInventory.hotbarSlots.size())
		{
			continue;
		}

		std::string itemId = playerInventory.hotbarSlots[i];

		if (!itemId.empty() && playerInventory.items[itemId] > 0)
		{
			const ItemDefinition* itemDef = itemRegistry.definitionFromId(std::stoi(itemId));

			if (itemDef)
			{
				auto* texture = assets.getTexture(itemDef->spriteKey()).get();

				sf::Sprite icon;
				icon.setTexture(*texture);

				auto bounds = icon.getLocalBounds();
				icon.setOrigin(bounds.width / 2.f, bounds.height / 2.f);

				icon.setPosition(
					x + slotSize / 2.f,
					y + slotSize / 2.f
				);

				win.draw(icon);

				int quantity = playerInventory.items[itemId];

				if (quantity > 1)
				{
					sf::Text countText;

					countText.setFont(
						*assets.getFont(fontContants::HOTBAR_UI_FONT)
					);

					countText.setString(
						std::to_string(quantity)
					);

					countText.setCharacterSize(16);

					if (i == equippedItem.selectedSlot)
					{
						countText.setFillColor(
							sf::Color(255, 245, 200)
						);
					}
					else
					{
						countText.setFillColor(
							sf::Color::White
						);
					}

					countText.setOutlineColor(sf::Color::Black);
					countText.setOutlineThickness(1.f);

					countText.setPosition(
						x + slotSize - 10.f,
						y - 2.f
					);	

					win.draw(countText);
				}
			}
		}
	}
}
