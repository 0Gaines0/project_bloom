#pragma once

#include "iComponent.h"
#include "../arthmitic/vector2.h"
#include <string>

class CShadow : public IComponent
{
	public: 
		std::string spriteKey;
		Vector2 offset;
		float scale;
		float alpha;

		CShadow(const std::string& spriteKey, const Vector2& offset, float scale, float alpha);



};
