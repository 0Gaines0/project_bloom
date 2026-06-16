#include "cInteractionAnimation.h"
#include "../constants/gameConstants.h"

CInteractionAnimation::CInteractionAnimation()
{
	this->tilling = false;
	this->tillingElapsedTime = 0.f;
	this->tillingDuration = interactionConstants::TILLING_DURATION;

	this->harvesting = false;
	this->harvestingElapsedTime = 0.f;
	this->harvestingDuration = interactionConstants::HARVESTING_DURATION;

	this->planting = false;
	this->plantingElapsedTime = 0.f;
	this->plantingDuration = interactionConstants::PLANTING_DURATION;
}
