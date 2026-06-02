#pragma once

#include "plantDefinition.h"
#include <string>
#include <unordered_map>

class PlantDefinitionRegistry
{
	private:
		std::unordered_map<std::string, PlantDefinition> m_plantDefinitions;

	public:
		PlantDefinitionRegistry();

		void registerPlantDefinition(const PlantDefinition& definitions);

		const PlantDefinition* definitionFromId(const std::string& itemId) const;
};
