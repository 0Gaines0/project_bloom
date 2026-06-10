#include "cParticle.h"

CParticle::CParticle()
{
	this->fadeOut = false;
	this->shrink = false;
}

CParticle::CParticle(float lifeTime)
{
	this->lifeTime = lifeTime;
}
