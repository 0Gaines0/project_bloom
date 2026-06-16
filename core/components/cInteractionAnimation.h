#pragma once
#include "iComponent.h"


class CInteractionAnimation : public IComponent
{
	public:
		
		CInteractionAnimation();

		bool tilling;
		float tillingElapsedTime;
		float tillingDuration;

		bool harvesting;
		float harvestingElapsedTime;
		float harvestingDuration;

		bool planting;
		float plantingElapsedTime;
		float plantingDuration;
};
