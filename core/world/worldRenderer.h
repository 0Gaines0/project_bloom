#pragma once

#include "chunkLoader.h"
#include "world.h"
#include "SFML/Graphics/RenderWindow.hpp"
#include "../resources/assets.h"

class WorldRenderer
{
	private:
		const World& m_world;
		
		int weightedRandom(const std::vector<int>& values, const std::vector<int>& weights);

	public:
		WorldRenderer(const World& world);
		~WorldRenderer();

		void draw(sf::RenderWindow& win, Assets& asset);


};
