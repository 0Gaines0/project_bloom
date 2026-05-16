#pragma once

#include "tileDefinition.h"
#include <cstddef>

class Tile 
{
private:
	const TileDefinition* m_definition = nullptr;

	bool m_tilled = false;
	bool m_watered = false;
	bool m_occupied = false;

	size_t m_occupyingEntityId = -1;

public:
	Tile();
	Tile(const TileDefinition* definition);
	~Tile();

	const TileDefinition* definition() const;
	void setDefinition(const TileDefinition* def);

	bool tilled() const;
	bool watered() const;
	bool occupied() const;

	void setTilled(bool value);
	void setWatered(bool value);
	void setOccupied(bool value);

	bool walkable() const;
	bool tillable() const;
	bool buildable() const;


	const size_t getOccupyingEntityId() const;
	void setOccupyingEntityId(size_t id);
	void clearOccupyingEntity();
};
