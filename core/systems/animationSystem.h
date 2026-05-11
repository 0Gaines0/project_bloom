#pragma once
#include "../managers/entityManager.h"
#include "../resources/assets.h"
#include <SFML/Graphics/RenderWindow.hpp>

class AnimationSystem
{
	private:

	public:
		AnimationSystem();	
		virtual ~AnimationSystem();


		void update(EntityManager& entityManager, Assets& assets, float deltaTime);
		void draw(sf::RenderWindow& win, EntityManager& entityManager);


};
