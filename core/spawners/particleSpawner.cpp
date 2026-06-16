#include "particleSpawner.h"
#include <cstdlib>
#include <iostream>
#include <memory>

ParticleSpawner::ParticleSpawner()
{}

void ParticleSpawner::spawnTillingParticles(const Vector2& position, EntityManager& manager, EntityBuilder& builder)
{	
	this->spawnParticles(animationConstants::DIRT_PARTICLE, 6, 12, position, manager, builder);
}

void ParticleSpawner::spawnHarvestingParticles(const std::string& particleSpriteStr, const Vector2& position, EntityManager& manager, EntityBuilder& builder)
{
	this->spawnParticles(animationConstants::HARVEST_CARROT_PARTICLE, 6, 12, position, manager, builder);
}

void ParticleSpawner::spawnPlantingParticles(const std::string& particleSpriteStr,const Vector2& position, EntityManager& manager, EntityBuilder& builder)
{
	this->spawnParticles(animationConstants::PLANT_PARTICLE, 6, 12, position, manager, builder);
}

void ParticleSpawner::spawnParticles(const std::string& particleSpriteStr, int minParticles, int maxParticles, const Vector2& position, EntityManager& manager, EntityBuilder& builder)
{
	const int minNumberOfParticles = minParticles;
	const int maxNumberOfParticles = maxParticles;
	int numberOfParticles = (rand() > RAND_MAX/2) ? minNumberOfParticles : maxNumberOfParticles;

	const float minNumXVelo = -45.f;
	const float maxNumXVelo = 45.f;

	const float minNumYVelo = -80.f;
	const float maxNumYVelo = -35.f;

	const float minGravity = 140.f;
	const float maxGravity = 200.f;

	const float minLifetime = 0.30f;
	const float maxLifeTime = 0.45f;

	std::shared_ptr<Entity> particlePtr = nullptr;

	for (int i = 0; i < numberOfParticles; i++)
	{
		float xVelo = this->randomFloat(maxNumXVelo, minNumXVelo); 
		float yVelo = this->randomFloat(maxNumYVelo, minNumYVelo);
		float gravity = this->randomFloat(maxGravity, minGravity);
		float lifeTime = this->randomFloat(maxLifeTime, minLifetime);
		particlePtr = manager.addEntity(entityTypeConstants::PARTICLE_ENTITY_TYPE);
		builder.buildParticle(particlePtr, position, Vector2(xVelo, yVelo), particleSpriteStr, gravity, lifeTime);
	}
}

float ParticleSpawner::randomFloat(const float max, const float min)
{
	return min + static_cast <float> (rand()) /( static_cast <float> (RAND_MAX/(max-min)));
}
