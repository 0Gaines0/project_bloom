#include "heldItemSystem.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <memory>
#include "../components/cTransform.h"
#include "../components/cEquippedItem.h"
#include "../constants/gameConstants.h"
#include "../components/cInventory.h"
#include <SFML/Graphics/Text.hpp>
#include "../item/itemConstants.h"
#include "../components/cInteractionAnimation.h"

HeldItemSystem::HeldItemSystem()
{}

void HeldItemSystem::draw(sf::RenderWindow& win, const ItemDefinitionRegistry& itemRegistry, Assets& assets, std::shared_ptr<Entity> player)
{
	this->drawHeldItem(win, itemRegistry, assets, player);
}

void HeldItemSystem::drawHeldItem(sf::RenderWindow& win, const ItemDefinitionRegistry& itemRegistry, Assets& assets, std::shared_ptr<Entity> player)
{
	auto& equipped = player->getComponent<CEquippedItem>();
	auto& transform = player->getComponent<CTransform>();

	if (equipped.itemId.empty())
	{
		return;
	}

	const ItemDefinition* itemDef =
		itemRegistry.definitionFromId(std::stoi(equipped.itemId));

	if (!itemDef)
	{
		return;
	}

	auto* texture = assets.getTexture(itemDef->spriteKey()).get();

	sf::Sprite itemSprite;
	itemSprite.setTexture(*texture);

	auto bounds = itemSprite.getLocalBounds();
	itemSprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
	
	float heldX = 12.f;
	float heldY = 4.f;
	float rotation = 0.f;

	if (itemDef->type() == ItemType::Tool)
	{
		heldX = 15.f;
		heldY = 2.f;
	}
	auto& cInteractionAnimation = player->getComponent<CInteractionAnimation>();
	if (cInteractionAnimation.tilling)
	{
		heldX = 18.f;
		heldY = 10.f;
		rotation = 45.f;
	}

	itemSprite.setRotation(rotation);
	itemSprite.setPosition(
			transform.position.x + heldX,
			transform.position.y + heldY	
			);

	win.draw(itemSprite);
}

