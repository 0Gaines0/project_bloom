#include "cTransform.h"

CTransform::CTransform(const Vector2& pos, const Vector2& velo, const Vector2& scale, float angle)
{
	this->position = pos;
	this->velocity = velo;
	this->prevPos = pos;
	this->scale = scale;
	this->angle = angle;
}
