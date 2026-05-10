#include "cShadow.h"

CShadow::CShadow(const std::string& textureKey, const Vector2& offset, float scale, float alpha)
{
	this->spriteKey = textureKey;
	this->offset = offset;
	this->scale = scale; 
	this->alpha = alpha;
}
