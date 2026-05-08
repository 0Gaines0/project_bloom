#pragma once
#include "worldEnums.h"

class TileDefinition
{
	private:
		int m_id;
		TileType m_type;
		GrowthState m_growthState;
		bool m_walkable;
		bool m_restorable;
		int m_tilesetIndex;

	public: 
		TileDefinition(int id, TileType type, GrowthState state, bool walkable, bool restorable, int tilesetIndex);

		int id() const;
		TileType type() const;
		GrowthState growthState() const;
		bool walkable() const;
		bool restorable() const;
		int tilesetIndex() const;

};
