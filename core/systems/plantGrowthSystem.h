#pragma once

#include "../managers/entityManager.h"


class PlantGrowthSystem
{
	public:
		PlantGrowthSystem();

		void update(EntityManager& manager, const float deltaTime);
};
