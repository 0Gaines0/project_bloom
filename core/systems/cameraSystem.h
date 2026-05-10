#pragma once

#include "SFML/Graphics/View.hpp"
#include <memory>
#include "../entity.h"

class CameraSystem
{
	public:
		CameraSystem();

		void init(sf::View& cameraView);
		void update(sf::View& cameraView, std::shared_ptr<Entity> actor);
};
