#pragma once
#include "iComponent.h"
#include "../arthmitic/vector2.h"

class CTransform : public IComponent
{
	public:
		Vector2 position;
		Vector2 velocity;
		Vector2 prevPos;
		Vector2 scale;
		float angle;

		CTransform(const Vector2& pos, const Vector2& velo, const Vector2& scale, float angle);
};
