#include "cProjectile.h"

CProjectile::CProjectile(float damage, float lifeTime, float speed)
{
	this->damage = damage;
	this->lifeTime = lifeTime;
	this->speed = speed;
	this->elapsedTime = 0.f;
}
