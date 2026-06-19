#pragma once

#include "iComponent.h"
#include <cstddef>

class CProjectile : public IComponent
{
	public:
		float damage;
		std::size_t targetEntityId;
		float lifeTime;
		float speed;
		float elapsedTime;

		CProjectile(float damage, float lifeTime, float speed);
};
