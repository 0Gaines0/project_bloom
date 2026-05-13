#include "tileDefinition.h"

TileDefinition::TileDefinition(
	int id,
	TileType type,
	bool walkable,
	bool tillable,
	bool buildable,
	bool blocksMovement,
	bool blocksPlacement,
	bool plantable,
	int tilesetIndex
)
	:
	m_id(id),
	m_type(type),
	m_walkable(walkable),
	m_tillable(tillable),
	m_buildable(buildable),
	m_blocksMovement(blocksMovement),
	m_blocksPlacement(blocksPlacement),
	m_plantable(plantable),
	m_tilesetIndex(tilesetIndex)
{
}

int TileDefinition::id() const
{
	return this->m_id;
}

TileType TileDefinition::type() const
{
	return this->m_type;
}

bool TileDefinition::walkable() const
{
	return this->m_walkable;
}

bool TileDefinition::tillable() const
{
	return this->m_tillable;
}

bool TileDefinition::buildable() const
{
	return this->m_buildable;
}

bool TileDefinition::blocksMovement() const
{
	return this->m_blocksMovement;
}

bool TileDefinition::blocksPlacement() const
{
	return this->m_blocksPlacement;
}

int TileDefinition::tilesetIndex() const
{
	return this->m_tilesetIndex;
}

bool TileDefinition::plantable() const
{
	return this->m_plantable;
}
