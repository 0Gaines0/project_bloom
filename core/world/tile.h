#pragma once
#include "tileDefinition.h"
#include "worldEnums.h"

class Tile 
{
	private:
		const TileDefinition* m_definition;
		GrowthState m_growthState;

	public:
		Tile();
		Tile(const TileDefinition* definition, GrowthState state);
		~Tile();

		const TileDefinition* definition() const;
		GrowthState growthState();

};
