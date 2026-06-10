#pragma once
#include "../managers/entityManager.h"



class ParticleSystem
{
	private:

	public:
		ParticleSystem();

		void update(EntityManager& manager, float deltaTime);
};
