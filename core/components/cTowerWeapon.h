#pragma once

#include "iComponent.h"
#include <cstddef>

class CTowerWeapon : public IComponent
{
	public:
		size_t parentTowerId;
		bool firing;
		float firingElapsedTime;
		float firingDuration;

		CTowerWeapon(size_t towerId);
};
