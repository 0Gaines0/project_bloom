#include "cCropGrowth.h"

CCropGrowth::CCropGrowth(const std::string& cropId, int finalStage, float timePerStage)
{
	this->currentStage = 0;
	this->elapsedTime = 0;
	this->readyToHarvest = false;

	this->cropId = cropId;
	this->finalStage = finalStage;
	this->timePerStage = timePerStage;
}
