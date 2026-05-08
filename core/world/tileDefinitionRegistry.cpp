#include "tileDefinitionRegistry.h"
#include "tileDefinition.h"

TileDefinitionRegistry::TileDefinitionRegistry()
{

}

TileDefinitionRegistry::~TileDefinitionRegistry()
{

}

void TileDefinitionRegistry::registerTileDefinition(const TileDefinition& definition)
{
	this->m_tileDefinitions.emplace(definition.id(), definition);
}

const TileDefinition* TileDefinitionRegistry::definitionFromId(int tileId) const
{
	auto it = this->m_tileDefinitions.find(tileId);

	if (it == this->m_tileDefinitions.end())
	{
		return nullptr;
	}

	return &it->second;
}


