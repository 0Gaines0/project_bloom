#pragma once

#include <string>
#include "iComponent.h"
class CAnimationStates : public IComponent
{
	public:
		CAnimationStates();

		std::string idle;
		std::string walk;
		std::string run;
};
