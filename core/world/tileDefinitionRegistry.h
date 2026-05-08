#pragma once
#include "tileDefinition.h"
#include <unordered_map>
#include <vector>

class TileDefinitionRegistry
{
	private:
		std::unordered_map<int, TileDefinition> m_tileDefinitions;

	public:
		TileDefinitionRegistry();
		~TileDefinitionRegistry();

		void registerTileDefinition(const TileDefinition& definition);
		const TileDefinition* definitionFromId(int tileId) const;

	
};
