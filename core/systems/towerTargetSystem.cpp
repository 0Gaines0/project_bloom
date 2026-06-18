#include "towerTargetSystem.h"
#include "../components/cTower.h"
#include "../components/cTransform.h"
#include "../components/cEnemy.h"
#include <cmath>
#include <iostream>

TowerTargetSystem::TowerTargetSystem()
{}

void TowerTargetSystem::update(EntityManager& manager)
{
	for (auto& entity : manager.getEntitiesOfType<CTower>())
{
	CTower& cTower = entity->getComponent<CTower>();
	CTransform& cTransform = entity->getComponent<CTransform>();

	float closestDistance = cTower.range;
	size_t closestEnemyId = 0;
	bool foundTarget = false;

	for (auto& enemy : manager.getEntitiesOfType<CEnemy>())
	{
		if (!enemy->isActive())
		{
			continue;
		}

		CTransform& enemyTransform =
			enemy->getComponent<CTransform>();

		float dx =
			enemyTransform.position.x - cTransform.position.x;

		float dy =
			enemyTransform.position.y - cTransform.position.y;

		float distance =
			std::sqrt((dx * dx) + (dy * dy));

		if (distance <= closestDistance)
		{
			closestDistance = distance;
			closestEnemyId = enemy->id();
			foundTarget = true;
		}
	}

	cTower.hasTarget = foundTarget;

	if (foundTarget)
	{
		std::cout << "Enemy found: " << closestEnemyId << std::endl;
		cTower.targetEntityId = closestEnemyId;
	}
	else
	{
		cTower.targetEntityId = 0;
	}
}

}
