#pragma once

#include "../managers/entityManager.h"
#include "../builders/entityBuilder.h"

class ProjectileSystem
{
	public:
		ProjectileSystem();

		void update(EntityManager& manager, EntityBuilder& builder ,float deltaTime);
};
