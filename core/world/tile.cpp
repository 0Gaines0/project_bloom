#include "tile.h"
#include "tileDefinition.h"

Tile::Tile()
	:
	m_definition(nullptr),
	m_tilled(false),
	m_watered(false),
	m_occupied(false)
{
}

Tile::Tile(const TileDefinition* definition)
	:
	m_definition(definition),
	m_tilled(false),
	m_watered(false),
	m_occupied(false)
{
}

Tile::~Tile()
{
}

const TileDefinition* Tile::definition() const
{
	return this->m_definition;
}

bool Tile::tilled() const
{
	return this->m_tilled;
}

bool Tile::watered() const
{
	return this->m_watered;
}

bool Tile::occupied() const
{
	return this->m_occupied;
}

void Tile::setTilled(bool value)
{
	this->m_tilled = value;
}

void Tile::setWatered(bool value)
{
	this->m_watered = value;
}

void Tile::setOccupied(bool value)
{
	this->m_occupied = value;
}

bool Tile::walkable() const
{
	if (!this->m_definition)
	{
		return false;
	}

	return this->m_definition->walkable();
}

bool Tile::tillable() const
{
	if (!this->m_definition)
	{
		return false;
	}

	return this->m_definition->tillable();
}

bool Tile::buildable() const
{
	if (!this->m_definition)
	{
		return false;
	}

	return this->m_definition->buildable();
}

void Tile::setDefinition(const TileDefinition* def)
{
	this->m_definition = def;
}


const size_t Tile::getOccupyingEntityId() const
{
	return this->m_occupyingEntityId;
}

void Tile::setOccupyingEntityId(size_t id)
{
	if (id == 18446744073709551615)
	{
		this->m_occupied = id;
		this->m_occupied = false;
	}
	else 
	{
		this->m_occupyingEntityId = id;
		this->m_occupied = true;
	}
}

void Tile::clearOccupyingEntity()
{
	this->m_occupied = false;
	this->m_occupyingEntityId = -1;
}
