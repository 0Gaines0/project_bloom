#include "playerControlSystem.h"

#include <memory>
#include "../components/cInput.h"
#include "../components/cVelocity.h"
#include "../arthmitic/vector2.h"
#include "../constants/gameConstants.h"

PlayerControlSystem::PlayerControlSystem()
{}

void PlayerControlSystem::update(std::shared_ptr<Entity> actor)
{
	CInput& input = actor->getComponent<CInput>();
	CVelocity& cVelocity = actor->getComponent<CVelocity>();
	Vector2 direction(0,0);

	if (input.up)
	{
		direction.y -= 1.f;
	}
	if (input.down)
	{
		direction.y += 1.f;
	}
	if (input.left)
	{
		direction.x -= 1.f;
	}
	if (input.right)
	{
		direction.x += 1.f;
	}

	if (direction.length() > 0.f)
	{
		direction.normalize();
	}
	cVelocity.velocity = direction * movementConstants::PLAYER_MOVE_SPEED; 
	
}
