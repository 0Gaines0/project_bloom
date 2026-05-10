#pragma once
#include <string>

enum TileType
{
	EMPTY,
	DEFAULT_GRASS,
	DEFAULT_DIRT,
	DEFAULT_STONE,
	RESTORING_GRASS_STAGE_ONE,
	GROWING_PLOT_TOP_LEFT_EMPTY,
	GROWING_PLOT_TOP_MID_EMPTY
};

enum GrowthState
{
	ALIVE,
	DEAD
};


namespace TileStrConstants {
	const std::string GRASS = "grass";
	const std::string DIRT = "dirt";
	const std::string STONE = "stone";
	const std::string EMPTY = "empty";
	
	const std::string RESTORING_GRASS_STAGE_ONE = "grass_growing_stage_one";
	const std::string GROWING_PLOT_TOP_LEFT_EMPTY = "growing_plot_top_left_empty"; 
	const std::string GROWING_PLOT_TOP_MID_EMPTY = "growing_plot_top_mid_empty";


	const std::string ALIVE = "alive";
	const std::string DEAD = "dead";
}

namespace DefinitionJsonStr {
	const std::string TYPE = "type";
	const std::string GROWTH_STATE = "growthState";
	const std::string WALKABLE = "walkable";
	const std::string RESTORABLE = "restorable";
	const std::string TILESET_INDEX = "tilesetIndex";
}

namespace FilePaths {
	const std::string TILE_DEFINITIONS_PATH = "assets/chunk/tile_definitions.json";
}


namespace ChunkConstants {
	constexpr int HEIGHT = 32;
	constexpr int WIDTH = 32;

}

struct ChunkCoord
{
	int x = 0;
	int y = 0;

	bool operator==(const ChunkCoord& other) const
	{
		return x == other.x && y == other.y;
	}
};

struct ChunkCoordHash
{
	std::size_t operator()(const ChunkCoord& coord) const
	{
		std::size_t h1 = std::hash<int>{}(coord.x);
		std::size_t h2 = std::hash<int>{}(coord.y);

		return h1 ^ (h2 << 1);
	}
};
