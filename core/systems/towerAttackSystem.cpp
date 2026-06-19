#include "towerAttackSystem.h"
#include "../components/cTower.h"
#include "../components/cTowerWeapon.h"
#include <cmath>
#include <iostream>
#include "../components/cTransform.h"
#include "../constants/gameConstants.h"

TowerAttackSystem::TowerAttackSystem()
{}

void TowerAttackSystem::update(EntityManager& manager, EntityBuilder& builder, float deltaTime)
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
		cWeapon.firingElapsedTime = 0.f;
		cTower.elapsedTime = 0.f;

		CTransform& targetTransform = target->getComponent<CTransform>();
		CTransform& weaponTransform = weapon->getComponent<CTransform>();

		float dx = targetTransform.position.x - weaponTransform.position.x;
		float dy = targetTransform.position.y - weaponTransform.position.y;

		float length = std::sqrt(dx * dx + dy * dy);

		Vector2 direction(
			dx / length,
			dy / length
		);

		if (length == 0.f)
		{
			continue;
		}

		float barrelLength = 16.f;

		Vector2 spawnPosition(
			weaponTransform.position.x + direction.x * barrelLength,
			weaponTransform.position.y + direction.y * barrelLength
		);

		float projectileSpeed = 160.f;

		Vector2 projectileVelocity(
			direction.x * projectileSpeed,
			direction.y * projectileSpeed
		);

		auto projectile = manager.addEntity(entityTypeConstants::PROJECTILE_ENTITY_TYPE);
		builder.buildProjectile(projectile, spawnPosition, projectileVelocity, weaponTransform.angle, animationConstants::PROJECTILE_IN_MOTION, cTower.targetEntityId, cTower.damage, projectileSpeed);
	}
}
