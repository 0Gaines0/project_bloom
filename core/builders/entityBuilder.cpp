#include "entityBuilder.h"
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>
#include <cstddef>
#include <iostream>
#include <memory>
#include <string>
#include "../components/components.h"
#include "../constants/gameConstants.h"
#include "../util/util.h"

EntityBuilder::EntityBuilder()
{

}

EntityBuilder::EntityBuilder(Assets& assets)
{
	this->assets = assets;
}

void EntityBuilder::buildPlayer(std::shared_ptr<Entity> e)
{
	auto pos = util::tileToWorldCenter(Vector2(16,16));
	auto velocity = Vector2(1.0,1.0);
	auto scale = Vector2(characterConstants::PLAYER_SCALE,characterConstants::PLAYER_SCALE);
	float angle = 0;
	e->addComponent<CTransform>(pos, velocity, scale, angle);
	e->addComponent<CInput>();

	auto animation = this->configureAnimation(animationConstants::PLAYER_IDLE, e->getComponent<CTransform>(), AnimationMode::LOOPING); 
	e->addComponent<CAnimation>(*animation, true);
	e->addComponent<CState>();
	e->getComponent<CState>().state = animationConstants::PLAYER_IDLE;

	e->addComponent<CAnimationStates>();
	CAnimationStates& states = e->getComponent<CAnimationStates>();
	states.idle = animationConstants::PLAYER_IDLE;
	states.walk = animationConstants::PLAYER_WALK;

	e->addComponent<CShadow>(textureConstants::PLAYER_SHADOW,Vector2(textureConstants::PLAYER_SHADOW_OFFSET_X,0),characterConstants::PLAYER_SCALE, textureConstants::PLAYER_SHADOW_ALPHA);
	e->addComponent<CInput>();
	e->addComponent<CVelocity>();
	e->addComponent<CInventory>();
	e->addComponent<CEquippedItem>();
	e->addComponent<CInteractionAnimation>();
	e->addComponent<CFootStep>();
	CFootStep& cFootStep = e->getComponent<CFootStep>();
	cFootStep.stepInterval = .30f;
	cFootStep.soundKey = sfxConstants::PLAYER_WALK_GRASS;
}

std::shared_ptr<Animation> EntityBuilder::configureAnimation(const std::string animationName, const CTransform& transform, const AnimationMode mode)
{
	auto animation = this->assets.getAnimation(animationName);
	animation->setMode(mode);
	animation->sprite().setPosition(transform.position.x, transform.position.y);
	animation->sprite().setScale(transform.scale.x, transform.scale.y);
	return animation;
}

void EntityBuilder::buildMouse(std::shared_ptr<Entity> e)
{
	auto pos = Vector2(0,0);
	auto velocity = Vector2(1.0,1.0);
	auto scale = Vector2(1,1);
	float angle = 0;

	e->addComponent<CTransform>(pos,velocity,scale,angle);
	std::string animationStr = animationConstants::MOUSE_HOVER;
	auto animation = this->configureAnimation(animationStr, e->getComponent<CTransform>(), AnimationMode::LOOPING); 

	e->addComponent<CAnimation>(*animation, animation->repeat());
	e->addComponent<CState>();
	e->getComponent<CState>().state = animationStr;

}

void EntityBuilder::buildSeed(std::shared_ptr<Entity> e, const std::string& seedType)
{
	Vector2 plantCoordPos (18,18);
	auto pos = util::tileToWorldCenter(plantCoordPos);
	auto velocity = Vector2(0,0);
	auto scale = Vector2(1,1);
	float angle = 0;
	e->addComponent<CTransform>(pos, velocity, scale, angle);

	auto animation = this->configureAnimation(seedType, e->getComponent<CTransform>(), AnimationMode::LOOPING);
	e->addComponent<CAnimation>(*animation, animation->repeat());
	e->addComponent<CState>();
	e->getComponent<CState>().state = seedType;

	e->addComponent<CPickup>(itemConstants::CARROT_SEED_ID,9);
}


void EntityBuilder::buildCrop(const Vector2& position, const std::string& cropId, std::shared_ptr<Entity> e, const ItemDefinitionRegistry& itemRegistry, const PlantDefinitionRegistry& plantRegistry)
{
	const PlantDefinition* plantDef =
		plantRegistry.definitionFromId(cropId);

	if (!plantDef)
	{
		return;
	}

	Vector2 pos = util::tileToWorldCenter(position);
	pos.y += plantConstants::Y_COORD_DRAW_OFFSET; 
	Vector2 velocity(0, 0);
	Vector2 scale(1, 1);
	float angle = 0.f;

	e->addComponent<CTransform>(pos, velocity, scale, angle);

	auto animation = this->configureAnimation(
		plantDef->animationKey(),
		e->getComponent<CTransform>(),
		AnimationMode::MANUAL
	);


	e->addComponent<CAnimation>(*animation, animation->repeat());
	e->getComponent<CAnimation>().animation.setFrame(0);

	e->addComponent<CState>();
	e->getComponent<CState>().state = plantDef->animationKey();

	e->addComponent<CCropGrowth>(
		cropId,
		plantDef->finalStage(),
		plantDef->timePerStage()
	);

}


void EntityBuilder::buildTool(const Vector2& tilePosition, const std::string& itemId, std::shared_ptr<Entity> actor, const ItemDefinitionRegistry& itemReg)
{
	const ItemDefinition* toolItemDef = itemReg.definitionFromId(std::stoi(itemId));
	if (!toolItemDef)
	{
		return;
	}

	auto pos = util::tileToWorldCenter(tilePosition);
	auto velocity = Vector2(0,0);
	auto scale = Vector2(1,1);
	float angle = 0;
	actor->addComponent<CTransform>(pos, velocity, scale, angle);

	auto animation = this->configureAnimation(toolItemDef->spriteKey(), actor->getComponent<CTransform>(), AnimationMode::LOOPING);
	actor->addComponent<CAnimation>(*animation, animation->repeat());
	actor->addComponent<CState>();
	actor->getComponent<CState>().state = toolItemDef->spriteKey();

	actor->addComponent<CPickup>(std::to_string(toolItemDef->id()),1);


}

void EntityBuilder::buildParticle(std::shared_ptr<Entity> particle, const Vector2& position, const Vector2& velocity, const std::string& particleStr, float gravity, float lifeTime)
{
	auto tilePos = util::worldToTile(position);
	auto pos = util::tileToWorldCenter(tilePos);
	auto scale = Vector2(1,1);
	float angle = 0;
	particle->addComponent<CTransform>(pos, velocity, scale, angle);
	
	particle->addComponent<CParticle>();
	CParticle& cParticle = particle->getComponent<CParticle>();
	cParticle.gravity = gravity;
	cParticle.lifeTime = lifeTime;
	cParticle.shrink = true;	

	auto animation = this->configureAnimation(particleStr, particle->getComponent<CTransform>(), AnimationMode::LOOPING);
	particle->addComponent<CAnimation>(*animation, animation->repeat());
	particle->addComponent<CState>();
	particle->getComponent<CState>().state = particleStr;
}


void EntityBuilder::buildTower(std::shared_ptr<Entity> entity, const Vector2& position, const std::string& towerAnimationStr)
{
	auto pos = util::tileToWorldCenter(position);
	auto scale = Vector2(1,1);
	float angle = 0;
	entity->addComponent<CTransform>(pos, Vector2(0,0), scale, angle);

	auto animation = this->configureAnimation(towerAnimationStr, entity->getComponent<CTransform>(), AnimationMode::LOOPING);
	entity->addComponent<CAnimation>(*animation, animation->repeat());
	entity->addComponent<CState>();
	entity->getComponent<CState>().state = towerAnimationStr;

	entity->addComponent<CTower>(200.f, 1, 1.0f);
}


void EntityBuilder::buildTowerWeapon(std::shared_ptr<Entity> weapon, const Vector2& towerPos, const std::string& towerWeaponStr, size_t parentTowerId)
{
	Vector2 tilePos = util::worldToTile(towerPos);
	Vector2 position = util::tileToWorldCenter(tilePos);
	position.y += towerConstants::WEAPON_Y_OFFSET;
	Vector2 velocity(0.f, 0.f);
	Vector2 scale(1.f, 1.f);
	float angle = 0.f;

	weapon->addComponent<CTransform>(
		position,
		velocity,
		scale,
		angle
	);

	auto animation = this->configureAnimation(
		towerWeaponStr,
		weapon->getComponent<CTransform>(),
		AnimationMode::MANUAL
	);

	weapon->addComponent<CAnimation>(
		*animation,
		animation->repeat()
	);

	weapon->getComponent<CAnimation>().animation.setFrame(0);

	weapon->addComponent<CState>();
	weapon->getComponent<CState>().state = towerWeaponStr;

	weapon->addComponent<CTowerWeapon>(
		parentTowerId
	);
}

void EntityBuilder::buildEnemy(std::shared_ptr<Entity> enemy, const Vector2& tilePosition, const std::string& enemyAnimationStr)
{
	Vector2 position = util::tileToWorldCenter(tilePosition);
	Vector2 velocity(0.f, 0.f);
	Vector2 scale(2.f, 2.f);
	float angle = 0.f;

	enemy->addComponent<CTransform>(
		position,
		velocity,
		scale,
		angle
	);

	auto animation = this->configureAnimation(
		enemyAnimationStr,
		enemy->getComponent<CTransform>(),
		AnimationMode::LOOPING
	);

	enemy->addComponent<CAnimation>(
		*animation,
		animation->repeat()
	);

	enemy->addComponent<CState>();
	enemy->getComponent<CState>().state = enemyAnimationStr;
	enemy->addComponent<CEnemy>();
}

void EntityBuilder::buildProjectile(std::shared_ptr<Entity> entity, const Vector2& towerWeaponPosition, const Vector2& velocity, const float angle, const std::string& projectileStr, size_t targetEntityId, float damage, float speed)
{
	Vector2 scale (1,1);

	entity->addComponent<CTransform>(
		towerWeaponPosition,
		velocity,
		scale,
		angle
	);

	auto animation = this->configureAnimation(
		projectileStr,
		entity->getComponent<CTransform>(),
		AnimationMode::LOOPING
	);

	entity->addComponent<CAnimation>(
		*animation,
		animation->repeat()
	);

	entity->addComponent<CState>();
	entity->getComponent<CState>().state = projectileStr;

	entity->addComponent<CProjectile>(
		damage,
		20.f,
		speed
	);
}

void EntityBuilder::buildProjectileExplosion(std::shared_ptr<Entity> entity, const Vector2& position, float angle, const std::string& explosionStr)
{
	Vector2 pos = position;
	Vector2 velocity(0.f, 0.f);
	Vector2 scale(1.f, 1.f);

	entity->addComponent<CTransform>(
		pos,
		velocity,
		scale,
		angle
	);

	auto animation = this->configureAnimation(
		explosionStr,
		entity->getComponent<CTransform>(),
		AnimationMode::ONESHOT
	);

	entity->addComponent<CAnimation>(
		*animation,
		animation->repeat()
	);

	entity->addComponent<CState>();
	entity->getComponent<CState>().state = explosionStr;
}
