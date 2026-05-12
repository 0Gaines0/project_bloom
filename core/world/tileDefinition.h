#pragma once
#include "worldEnums.h"
#include <string>

class TileDefinition
{
private:
	int m_id;

	TileType m_type;

	bool m_walkable;

	bool m_tillable;

	bool m_buildable;

	bool m_blocksMovement;

	bool m_blocksPlacement;

	int m_tilesetIndex;

public:
	TileDefinition(
		int id,
		TileType type,
		bool walkable,
		bool tillable,
		bool buildable,
		bool blocksMovement,
		bool blocksPlacement,
		int tilesetIndex
	);

	int id() const;

	TileType type() const;

	bool walkable() const;

	bool tillable() const;

	bool buildable() const;

	bool blocksMovement() const;

	bool blocksPlacement() const;

	int tilesetIndex() const;
};
