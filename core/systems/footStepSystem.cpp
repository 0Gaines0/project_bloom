#include "footStepSystem.h"
#include "soundSystem.h"
#include "../components/cFootStep.h"
#include "../components/cVelocity.h"

FootStepSystem::FootStepSystem()
{}

void FootStepSystem::update(EntityManager& manager, SoundSystem& soundSystem, Assets& assets, const float deltaTime)
{
	for (auto& entity : manager.getEntitiesOfType<CFootStep>())
	{
		CVelocity& velocity = entity->getComponent<CVelocity>();	
		if (velocity.velocity.length() > 0.01f)
		{
			CFootStep& cStep = entity->getComponent<CFootStep>();
			cStep.elapsedTime += deltaTime;

			if (cStep.elapsedTime >= cStep.stepInterval)
			{
				cStep.elapsedTime = 0.f;
				soundSystem.play(cStep.soundKey, assets);
			}
		}
	}
}
