#include "towerWeaponSystem.h"
#include "../components/cTowerWeapon.h"
#include "../components/cTransform.h"
#include "../constants/gameConstants.h"
#include "../components/cTower.h"
#include "cmath"
#include <cmath>
#include <iostream>
#include "../components/cAnimation.h"

TowerWeaponSystem::TowerWeaponSystem()
{
}

void TowerWeaponSystem::update(EntityManager& manager, float deltaTime)
{
	for (auto& weapon : manager.getEntitiesOfType<CTowerWeapon>())
	{
		CTowerWeapon& cTowerWeapon =
			weapon->getComponent<CTowerWeapon>();

		auto tower =
			manager.getEntityById(cTowerWeapon.parentTowerId);

		if (!tower || !tower->isActive())
		{
			weapon->deactivate();
			continue;
		}

		CTransform& weaponTransform =
			weapon->getComponent<CTransform>();

		CTransform& towerTransform =
			tower->getComponent<CTransform>();

		weaponTransform.position.x = towerTransform.position.x;
		weaponTransform.position.y =
			towerTransform.position.y + towerConstants::WEAPON_Y_OFFSET;

		CTower& cTower =
			tower->getComponent<CTower>();

		if (cTower.hasTarget)
		{
			auto target =
				manager.getEntityById(cTower.targetEntityId);

			if (target && target->isActive())
			{
				CTransform& targetTransform =
					target->getComponent<CTransform>();

				float dx = targetTransform.position.x - weaponTransform.position.x;
				float dy = targetTransform.position.y - weaponTransform.position.y;

				weaponTransform.angle = std::atan2(dy, dx) * 180.f / M_PI;
				weaponTransform.angle += towerConstants::WEAPON_ROTATION_OFFSET;	
			}
		}
			if (cTowerWeapon.firing)
			{
				cTowerWeapon.firingElapsedTime += deltaTime;

				CAnimation& cAnimation = weapon->getComponent<CAnimation>();

				float frameDuration = 0.05f;

				int frame =
					1 + static_cast<int>(
						cTowerWeapon.firingElapsedTime / frameDuration
					);

				if (frame >= cAnimation.animation.getFrameCount())
				{
					cTowerWeapon.firing = false;
					cTowerWeapon.firingElapsedTime = 0.f;
					cAnimation.animation.setFrame(0);
				}
				else
				{
					cAnimation.animation.setFrame(frame);
				}
			}
			else
			{
				CAnimation& cAnimation = weapon->getComponent<CAnimation>();
				cAnimation.animation.setFrame(0);
			}
		}
}
