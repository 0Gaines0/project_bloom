#include "shadowSystem.h"
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include "../components/cShadow.h"
#include "../components/cTransform.h"
#include "../constants/gameConstants.h"

ShadowSystem::ShadowSystem()
{
}

void ShadowSystem::draw(sf::RenderWindow& window, EntityManager& manager, Assets& assets)
{
	sf::Sprite sprite;

	for (auto& entity : manager.getEntitiesOfType<CShadow>())
	{
		if (!entity->hasComponent<CTransform>())
		{
			continue;
		}

		CShadow& shadow = entity->getComponent<CShadow>();
		sf::Texture* shadowTexture = assets.getTexture(shadow.spriteKey).get();
		if (!shadowTexture)
		{
			continue;
		}

		Vector2 shadowPos = entity->getComponent<CTransform>().position + shadow.offset;

		sprite.setTexture(*shadowTexture);
		sprite.setTextureRect(sf::IntRect(0,0, shadowTexture->getSize().x, shadowTexture->getSize().y));

		sprite.setPosition(shadowPos.x, shadowPos.y);
		sprite.setScale(shadow.scale, shadow.scale);

		sf::Color color = sprite.getColor();
		color.a = static_cast<sf::Uint8>(255 * shadow.alpha);
		sprite.setColor(color);

		window.draw(sprite);

	}
}
