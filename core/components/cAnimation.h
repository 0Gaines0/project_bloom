#pragma once 

#include "iComponent.h"
#include "../resources/animation.h"
#include "cTransform.h"
#include <string>

class CAnimation : public IComponent
{

	public: 
		Animation animation;
		bool repeat;


		CAnimation();
		CAnimation(const Animation& animation, bool repeat);

		void setAnimation (const Animation& animation);
		
		void transform(const CTransform& transform);


};
