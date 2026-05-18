#pragma once

#include "iComponent.h"
#include <string>

class CEquippedItem : public IComponent
{
	public:
		CEquippedItem();

		int selectedSlot = 0;
		std::string itemId;
};
