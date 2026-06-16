#include "cParticle.h"

CParticle::CParticle()
{
	this->elapsedTime = 0.0f;
	this->fadeOut = false;
	this->shrink = false;
}

CParticle::CParticle(float lifeTime) : CParticle()
{
	this->lifeTime = lifeTime;
}
