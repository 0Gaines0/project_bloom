#pragma once

#include "../components/cInput.h"
#include "../components/cEquippedItem.h"
#include "../components/cInventory.h"
#include "../resources/assets.h"

class HotbarSystem
{
	private:

	public:
		HotbarSystem();

		void update(CInput& input, CInventory& cInventory, CEquippedItem& equippedItem);

};
