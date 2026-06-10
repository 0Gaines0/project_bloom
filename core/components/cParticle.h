#pragma once
#include "iComponent.h"


class CParticle : public IComponent
{
	public:
		float lifeTime;
		float elapsedTime;

		float gravity;

		bool fadeOut;
		bool shrink;

		CParticle();
		CParticle(float lifeTime);
};
