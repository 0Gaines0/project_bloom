#pragma once
#include "iComponent.h"
#include <string>


class CCropGrowth : public IComponent
{
	public:
		std::string cropId;

		int currentStage;
		int finalStage;

		float elapsedTime;
		float timePerStage;

		bool readyToHarvest;

		CCropGrowth(const std::string& cropId, int finalStage, float timePerStage);
};
