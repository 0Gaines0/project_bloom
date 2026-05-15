#pragma once

#include "itemDefinition.h"
#include <unordered_map>

class ItemDefinitionRegistry
{
	private:
		std::unordered_map<int, ItemDefinition> m_itemDefinitions;

	public:
		ItemDefinitionRegistry();

		void registerItemDefinition(const ItemDefinition& definition);

		const ItemDefinition* definitionFromId(int itemId) const;

};
