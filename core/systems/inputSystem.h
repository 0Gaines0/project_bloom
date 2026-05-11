#pragma once

#include <memory>
#include "../actions/action.h"
#include "../entity.h"

class InputSystem
{
	private:

	public:
		InputSystem();

		void handleAction(const Action& action, std::shared_ptr<Entity> actor);
};
