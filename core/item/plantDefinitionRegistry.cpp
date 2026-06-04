#include "plantDefinitionRegistry.h"
#include "plantDefinition.h"
#include <string>
#include "iostream"


PlantDefinitionRegistry::PlantDefinitionRegistry()
{}

void PlantDefinitionRegistry::registerPlantDefinition(const PlantDefinition& definition)
{
	this->m_plantDefinitions.emplace(definition.id(), definition);
}


const PlantDefinition* PlantDefinitionRegistry::definitionFromId(const std::string& plantId) const
{
	auto it = this->m_plantDefinitions.find(plantId);
	if (it == this->m_plantDefinitions.end())
	{
		return nullptr;
	}
	return &it->second;
}
