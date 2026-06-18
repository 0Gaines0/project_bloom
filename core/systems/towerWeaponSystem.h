#pragma once

#include "../managers/entityManager.h"

class TowerWeaponSystem
{
	private:

	public:
		TowerWeaponSystem();

		void update(EntityManager& manager, float deltaTime);
};
