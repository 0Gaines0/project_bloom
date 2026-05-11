#pragma once

#include "../managers/entityManager.h"

class MovementSystem
{
	public:
		MovementSystem();

		void update(EntityManager& manager, float deltaTime);
};
