#include "cInteractionAnimation.h"
#include "../constants/gameConstants.h"

CInteractionAnimation::CInteractionAnimation()
{
	this->tilling = false;
	this->tillingElapsedTime = 0.f;
	this->tillingDuration = interactionConstants::TILLING_DURATION;
}
