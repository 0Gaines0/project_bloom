#include "movementSystem.h"
#include "../components/cVelocity.h"
#include "../components/cTransform.h"
#include "../constants/gameConstants.h"

MovementSystem::MovementSystem()
{
}

void MovementSystem::update(EntityManager& manager, float deltaTime)
{
	for (auto& entity : manager.getEntitiesOfType<CVelocity>())
	{
		CVelocity& velocity = entity->getComponent<CVelocity>();
		CTransform& transform = entity->getComponent<CTransform>();
		transform.position += velocity.velocity * deltaTime;
		if (velocity.velocity.x < 0)
		{
			transform.scale.x = -characterConstants::PLAYER_SCALE;
		}
		else
		{
			transform.scale.x = characterConstants::PLAYER_SCALE;
		}
	}
}
