#include "projectileSystem.h"
#include "../components/cProjectile.h"
#include "../components/cTransform.h"
#include "../components/cEnemy.h"
#include <cmath>

ProjectileSystem::ProjectileSystem()
{}

void ProjectileSystem::update(EntityManager& manager, EntityBuilder& builder , float deltaTime)
{
	for (auto& entity : manager.getEntitiesOfType<CProjectile>())
	{
		CProjectile& cProjectile = entity->getComponent<CProjectile>();
		CTransform& cTransform = entity->getComponent<CTransform>();
	
		cTransform.position += cTransform.velocity * deltaTime;
		cProjectile.elapsedTime += deltaTime;

		if (cProjectile.elapsedTime >= cProjectile.lifeTime)
		{
			entity->deactivate();
			continue;
		}

		for (auto& enemyEntity : manager.getEntitiesOfType<CEnemy>())
		{
			if (!enemyEntity->isActive())
			{
				continue;
			}

			CTransform& enemyTransform = enemyEntity->getComponent<CTransform>();
			float dx = enemyTransform.position.x - cTransform.position.x;
			float dy = enemyTransform.position.y - cTransform.position.y;
			float distance = std::sqrt(dx*dx+dy*dy);

			constexpr float HIT_RADIUS = 8.f;

			if (distance <= HIT_RADIUS)
			{
				// ADD CHEALTH HERE
				auto explosionEntity = manager.addEntity(entityTypeConstants::PROJECTILE_EXPLOSION_ENTITY_TYPE);
				builder.buildProjectileExplosion(explosionEntity, cTransform.position, cTransform.angle, animationConstants::PROJECTILE_IMPACT);
				entity->deactivate();
				

				break;
			}
		}
	}


}
