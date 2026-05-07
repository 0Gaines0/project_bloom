#include "cAnimation.h"
#include "cTransform.h"

CAnimation::CAnimation()
{
	this->repeat = false;
}

CAnimation::CAnimation(const Animation& animation, bool repeat)
{
	this->animation = animation;
	this->repeat = repeat;
}

void CAnimation::setAnimation(const Animation& animation)
{
	this->animation = animation;
	this->repeat = animation.repeat();
	this->animation.reset();
}

void CAnimation::transform(const CTransform& transform)
{
	this->animation.sprite().setPosition(transform.position.x, transform.position.y);
	this->animation.sprite().setScale(transform.scale.x, transform.scale.y);
	this->animation.sprite().setRotation(transform.angle);
}
