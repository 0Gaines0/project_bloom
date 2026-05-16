#pragma once

#include "iComponent.h"
#include <string>

class CPickup : public IComponent
{
	public:
		std::string itemId;
		int quantity = 1;

		CPickup(const std::string& itemId, int quantity);
};
