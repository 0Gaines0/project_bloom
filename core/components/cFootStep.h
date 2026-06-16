#pragma once

#include "iComponent.h"
#include <string>

class CFootStep : public IComponent
{
	public:
		float elapsedTime;
		float stepInterval;
		std::string soundKey;

		CFootStep();
};
