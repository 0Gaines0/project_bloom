#include "characterMovementSystem.h"
#include "../components/cVelocity.h"
#include "../components/cTransform.h"
#include "../constants/gameConstants.h"
#include "../components/cAnimationStates.h"
#include "../components/cState.h"
#include <cstdlib>

CharacterMovementSystem::CharacterMovementSystem()
{
}

void CharacterMovementSystem::update(EntityManager& manager, float deltaTime)
{
	for (auto& entity : manager.getEntitiesOfType<CVelocity>())
	{
		CAnimationStates& animationStates = entity->getComponent<CAnimationStates>();
		CState& state = entity->getComponent<CState>();
		CVelocity& velocity = entity->getComponent<CVelocity>();
		if (velocity.velocity.length() > 0.01f)
		{
			state.state = animationStates.walk;
		}
		else 
		{
			state.state = animationStates.idle;
		}
		CTransform& transform = entity->getComponent<CTransform>();
		transform.position += velocity.velocity * deltaTime;
		if (velocity.velocity.x < 0)
		{
			transform.scale.x = -characterConstants::PLAYER_SCALE;
		}
		else if (velocity.velocity.x > 0)
		{
			transform.scale.x = characterConstants::PLAYER_SCALE;
		}
	}
}
