#include "heldItemSystem.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <memory>
#include "../components/cTransform.h"
#include "../components/cEquippedItem.h"

HeldItemSystem::HeldItemSystem()
{}

void HeldItemSystem::draw(sf::RenderWindow& win, const ItemDefinitionRegistry& itemRegistry, Assets& assets, std::shared_ptr<Entity> player)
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

	itemSprite.setPosition(
		transform.position.x + 12.f,
		transform.position.y + 4.f
	);

	win.draw(itemSprite);
}
