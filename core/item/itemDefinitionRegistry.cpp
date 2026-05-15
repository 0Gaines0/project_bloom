#include "itemDefinitionRegistry.h"
#include "itemDefinition.h"

ItemDefinitionRegistry::ItemDefinitionRegistry()
{
	
}


void ItemDefinitionRegistry::registerItemDefinition(const ItemDefinition& item)
{
	this->m_itemDefinitions.emplace(item.id(), item);
}

const ItemDefinition* ItemDefinitionRegistry::definitionFromId(int itemId) const
{
	auto it = this->m_itemDefinitions.find(itemId);
	if (it == this->m_itemDefinitions.end())
	{
		return nullptr;
	}
	return &it->second;
}
