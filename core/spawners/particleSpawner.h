#pragma once

#include "../managers/entityManager.h"
#include "../builders/entityBuilder.h"

class ParticleSpawner
{
	private:
		float randomFloat(const float max, const float min);
		
		void spawnParticles(const std::string& particleSpriteStr, int minParticles, int maxParticles, const Vector2& position, EntityManager& manager, EntityBuilder& builder);

	public:
		ParticleSpawner();

		void spawnTillingParticles(const Vector2& position, EntityManager& manager, EntityBuilder& builder);

		void spawnHarvestingParticles(const std::string& particleSpriteStr,const Vector2& position, EntityManager& manager, EntityBuilder& builder);

		void spawnPlantingParticles(const std::string& particleSpriteStr,const Vector2& position, EntityManager& manager, EntityBuilder& builder);
};
