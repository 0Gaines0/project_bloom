#include "particleSystem.h"
#include "../components/cParticle.h"
#include "../components/cTransform.h"
#include <iostream>
ParticleSystem::ParticleSystem()
{}

void ParticleSystem::update(EntityManager& manager, float deltaTime)
{
	for (auto& particle : manager.getEntitiesOfType<CParticle>())
	{
		CParticle& cParticle = particle->getComponent<CParticle>();
		CTransform& cTransform = particle->getComponent<CTransform>();

		cTransform.velocity.y += cParticle.gravity * deltaTime;

		cTransform.position.x += cTransform.velocity.x * deltaTime;
		cTransform.position.y += cTransform.velocity.y * deltaTime;

		cParticle.elapsedTime += deltaTime;

		if (cParticle.elapsedTime >= cParticle.lifeTime)
		{
			particle->deactivate();
		}
	}
}
