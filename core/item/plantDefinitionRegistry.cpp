#include "plantDefinitionRegistry.h"
#include "plantDefinition.h"
#include <string>

PlantDefinitionRegistry::PlantDefinitionRegistry()
{}

void PlantDefinitionRegistry::registerPlantDefinition(const PlantDefinition& definition)
{
	this->m_plantDefinitions.emplace(definition.id(), definition);
}


const PlantDefinition* PlantDefinitionRegistry::definitionFromId(const std::string& itemId) const
{
	auto it = this->m_plantDefinitions.find(itemId);
	if (it == this->m_plantDefinitions.end())
	{
		return nullptr;
	}
	return &it->second;
}
