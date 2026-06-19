#pragma once

#include "../managers/entityManager.h"

class CharacterMovementSystem
{
	public:
		CharacterMovementSystem();

		void update(EntityManager& manager, float deltaTime);
};
