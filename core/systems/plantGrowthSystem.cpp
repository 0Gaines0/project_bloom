#include "plantGrowthSystem.h"
#include "../components/cCropGrowth.h"
#include "../components/cAnimation.h"

PlantGrowthSystem::PlantGrowthSystem()
{}

void PlantGrowthSystem::update(EntityManager& manager, const float deltaTime)
{
	for (auto& e : manager.getEntitiesOfType<CCropGrowth>())
	{
		CCropGrowth& cropGrowth = e->getComponent<CCropGrowth>();
		if (cropGrowth.readyToHarvest)
		{
			continue;
		}
		float currentElapsedTime = cropGrowth.elapsedTime += deltaTime;
		if (currentElapsedTime >=  cropGrowth.timePerStage)
		{
			CAnimation& cAnimation = e->getComponent<CAnimation>();
			cropGrowth.currentStage++;
			cropGrowth.elapsedTime = 0.f;
			if (cropGrowth.currentStage >= cropGrowth.finalStage)
			{
				cropGrowth.currentStage = cropGrowth.finalStage;
				cropGrowth.readyToHarvest = true;
			}
			cAnimation.animation.setFrame(cropGrowth.currentStage);
		}
	}
}
