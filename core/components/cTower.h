#pragma once

#include "iComponent.h"
#include <cstddef>

class CTower : public IComponent
{
	public:
		float range;
		float damage;
		float attackCooldown;
		float elapsedTime;
		size_t targetEntityId;
		size_t weaponEntityId;
		bool hasTarget;

		CTower(float range, float damage, float attackCooldown);
		
};
