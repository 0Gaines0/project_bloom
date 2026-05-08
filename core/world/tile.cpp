#include "tile.h"
#include "tileDefinition.h"
#include "worldEnums.h"

Tile::Tile(const TileDefinition* definition, GrowthState state)
{
	this->m_definition = definition;
	this->m_growthState = state;
}

Tile::~Tile()
{

}

const TileDefinition* Tile::definition() const 
{
	return this->m_definition;
}

GrowthState Tile::growthState()
{
	return this->m_growthState;
}
