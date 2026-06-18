#pragma once

#include "../managers/entityManager.h"

class TowerAttackSystem
{
	public:
		TowerAttackSystem();

		void update(EntityManager& manager, float deltaTime);
};
