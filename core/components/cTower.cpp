#include "cTower.h"



CTower::CTower(float range, float damage, float attackCooldown)
{
	this->range = range;
	this->damage = damage;
	this->attackCooldown = attackCooldown;
	this->elapsedTime = 0.f;
	this->hasTarget = false;
	this->targetEntityId = 0;
	this->weaponEntityId = 0;
}
