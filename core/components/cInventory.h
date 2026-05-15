#pragma once

#include "iComponent.h"
#include <string>
#include <unordered_map>

class CInventory : public IComponent
{
	public:
		CInventory();

		std::unordered_map<std::string, int> items;
};
