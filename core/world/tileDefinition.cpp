#include "tileDefinition.h"
#include "worldEnums.h"

TileDefinition::TileDefinition(int id, TileType type, GrowthState state, bool walkable, bool restorable, int tilesetIndex)
{
	this->m_id = id;
	this->m_type = type;
	this->m_growthState = state;
	this->m_walkable = walkable;
	this->m_restorable = restorable;
	this->m_tilesetIndex = tilesetIndex;
}

int TileDefinition::id() const 
{
	return this->m_id;
}

TileType TileDefinition::type() const
{
	return this->m_type;
}

GrowthState TileDefinition::growthState() const
{
	return this->m_growthState;
}

bool TileDefinition::walkable() const
{
	return this->m_walkable;
}

bool TileDefinition::restorable() const
{
	return this->m_restorable;
}

int TileDefinition::tilesetIndex() const
{
	return this->m_tilesetIndex;
}

