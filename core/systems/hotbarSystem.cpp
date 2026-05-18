#include "hotbarSystem.h"
#include "../constants/gameConstants.h"

HotbarSystem::HotbarSystem()
{

}


void HotbarSystem::update(CInput& input,CInventory& cInventory, CEquippedItem& equippedItem)
{
	if (input.hotbarNextPressed)
	{
		if (equippedItem.selectedSlot == hotbarConstants::TOTAL_SLOT_COUNT - 1)
		{
			equippedItem.selectedSlot = 0;
		}
		else {
			equippedItem.selectedSlot++;
		}
	}
	if (input.hotbarLastPressed)
	{
		if (equippedItem.selectedSlot == 0)
		{
			equippedItem.selectedSlot = hotbarConstants::TOTAL_SLOT_COUNT - 1;
		}
		else {
			equippedItem.selectedSlot--;
		}
	}

	equippedItem.itemId = cInventory.hotbarSlots[equippedItem.selectedSlot];
	input.hotbarNextPressed = false;
	input.hotbarLastPressed = false;

}
