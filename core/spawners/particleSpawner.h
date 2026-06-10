#pragma once

#include "../managers/entityManager.h"
#include "../builders/entityBuilder.h"

class ParticleSpawner
{
	private:
		float randomFloat(const float max, const float min);

	public:
		ParticleSpawner();

		void spawnTillingDirt(const Vector2& position, EntityManager& manager, EntityBuilder& builder);
};
