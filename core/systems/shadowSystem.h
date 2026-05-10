#pragma once

#include "../managers/entityManager.h"
#include "../resources/assets.h"
#include "SFML/Graphics/RenderWindow.hpp"

class ShadowSystem
{
	private:

	public:
		ShadowSystem();

		void draw(sf::RenderWindow& window, EntityManager& manager, Assets& assets);
};
