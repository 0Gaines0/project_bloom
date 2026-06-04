#pragma once

#include "SFML/Graphics/RenderWindow.hpp"
#include "../item/itemDefinitionRegistry.h"
#include "../resources/assets.h"
#include <memory>
#include "../entity.h"

class HeldItemSystem
{
	private:
		void drawHeldItem(sf::RenderWindow& win, const ItemDefinitionRegistry& itemRegistry, Assets& assets, std::shared_ptr<Entity> player);
		
	public:
		HeldItemSystem();

		void draw(sf::RenderWindow& win, const ItemDefinitionRegistry& itemRegistry, Assets& assets, std::shared_ptr<Entity> player);
};
