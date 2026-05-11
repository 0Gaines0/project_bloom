#pragma once

#include <memory>
#include "../entity.h"

class PlayerControlSystem
{
	public:
		PlayerControlSystem();

		void update(std::shared_ptr<Entity> actor);
};
