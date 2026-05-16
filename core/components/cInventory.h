#pragma once

#include "iComponent.h"
#include <string>
#include <unordered_map>
#include <vector>

class CInventory : public IComponent
{
	public:
		CInventory();

		std::unordered_map<std::string, int> items;
		std::vector<std::string> hotbarSlots;
};
