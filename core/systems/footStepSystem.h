#pragma once

#include "../managers/entityManager.h"
#include "soundSystem.h"
#include "../resources/assets.h"

class FootStepSystem
{

	private:

	public:
		FootStepSystem();

		void update(EntityManager& manager, SoundSystem& soundSystem, Assets& assets, const float deltaTime);

};
