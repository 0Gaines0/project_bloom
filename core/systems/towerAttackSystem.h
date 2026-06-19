#pragma once

#include "../managers/entityManager.h"
#include "../builders/entityBuilder.h"

class TowerAttackSystem
{
	public:
		TowerAttackSystem();

		void update(EntityManager& manager, EntityBuilder& builder, float deltaTime);
};
