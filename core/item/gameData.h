#pragma once
#include "definitionLoader.h"
#include "itemDefinitionRegistry.h"
#include "itemConstants.h"
#include "plantDefinitionRegistry.h"

class GameData
{
	private:
		DefinitionLoader m_definitionLoader;
		PlantDefinitionRegistry m_plantRegistry;
		ItemDefinitionRegistry m_itemRegistry;

	public:
		void load()
		{
			this->m_definitionLoader.loadItemDefinitions(this->m_itemRegistry, itemDefinitionConstants::PATH);
			this->m_definitionLoader.loadPlantDefinitions(this->m_plantRegistry,plantDefinitionConstants::PATH); 
		}

		const ItemDefinitionRegistry& items() const
		{
			return this->m_itemRegistry;
		}

		const PlantDefinitionRegistry& plants() const
		{
			return this->m_plantRegistry;
		}
};
