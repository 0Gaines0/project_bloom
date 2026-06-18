#include "towerAttackSystem.h"
#include "../components/cTower.h"
#include "../components/cTowerWeapon.h"
#include <iostream>

TowerAttackSystem::TowerAttackSystem()
{}

void TowerAttackSystem::update(EntityManager& manager, float deltaTime)
{
	for (auto& tower : manager.getEntitiesOfType<CTower>())
	{
		CTower& cTower = tower->getComponent<CTower>();

		cTower.elapsedTime += deltaTime;

		if (!cTower.hasTarget)
		{
			continue;
		}

		if (cTower.elapsedTime < cTower.attackCooldown)
		{
			continue;
		}

		auto target = manager.getEntityById(cTower.targetEntityId);

		if (!target || !target->isActive())
		{
			cTower.hasTarget = false;
			cTower.targetEntityId = 0;
			continue;
		}

		auto weapon = manager.getEntityById(cTower.weaponEntityId);

		if (!weapon || !weapon->isActive())
		{
			continue;
		}

		CTowerWeapon& cWeapon =
			weapon->getComponent<CTowerWeapon>();

		cWeapon.firing = true;
		std::cout << "START FIRING" << std::endl;
		cWeapon.firingElapsedTime = 0.f;
		cTower.elapsedTime = 0.f;
	}
}
