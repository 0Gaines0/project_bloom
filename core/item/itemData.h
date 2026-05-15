#pragma once
#include "itemDefinitionLoader.h"
#include "itemDefinitionRegistry.h"
#include "itemConstants.h"

class ItemData
{
	private:
		ItemDefinitionRegistry m_itemRegistry;
		ItemDefinitionLoader m_itemLoader;

	public:
		void load()
		{
			this->m_itemLoader.loadItemDefinitions(this->m_itemRegistry, itemDefinitionConstants::PATH);
		}

		const ItemDefinitionRegistry& items() const
		{
			return this->m_itemRegistry;
		}
};
