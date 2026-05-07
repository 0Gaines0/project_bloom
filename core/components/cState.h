#pragma once

#include "iComponent.h"
#include <string>

class CState : public IComponent
{
	public:
		std::string state;
		
		CState();
		CState(std::string& state);
};
