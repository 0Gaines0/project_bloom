#pragma once
#include "iComponent.h"


class CInteractionAnimation : public IComponent
{
	public:
		
		CInteractionAnimation();

		bool tilling;
		float tillingElapsedTime;
		float tillingDuration;
};
