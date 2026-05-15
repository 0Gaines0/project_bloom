#pragma once 

#include "worldEnums.h"
#include <unordered_map>
#include <vector>
#include "chunk.h"
#include "chunkLoader.h"
#include "tileDefinitionRegistry.h"
#include "../constants/gameConstants.h"

class World
{
	private:
		std::unordered_map<ChunkCoord, Chunk, ChunkCoordHash> m_chunkMap;
		TileDefinitionRegistry tileDefinitionRegistry;
		ChunkLoader chunkLoader;

		void refreshTileVisual(Tile* tile, const Vector2& coord);
		void applyTilledTransitions(const Vector2& centerCoord);
	

const std::unordered_map<int, int> TILLED_MASK_A = {
	{ tileMaskConstants::TOP,          tileConstants::GRASS_TILLED_TOP_A },
	{ tileMaskConstants::RIGHT,        tileConstants::GRASS_TILLED_RIGHT_A },
	{ tileMaskConstants::BOTTOM,       tileConstants::GRASS_TILLED_BOTTOM_A },
	{ tileMaskConstants::LEFT,         tileConstants::GRASS_TILLED_LEFT_A },

	{ tileMaskConstants::TOP_LEFT,     tileConstants::GRASS_TILLED_TOP_LEFT_A },
	{ tileMaskConstants::TOP_RIGHT,    tileConstants::GRASS_TILLED_TOP_RIGHT_A },
	{ tileMaskConstants::BOTTOM_RIGHT, tileConstants::GRASS_TILLED_BOTTOM_RIGHT_A },
	{ tileMaskConstants::BOTTOM_LEFT,  tileConstants::GRASS_TILLED_BOTTOM_LEFT_A },
	{ tileMaskConstants::TOP_AND_BOTTOM, tileConstants::GRASS_TILLED_TOP_BOTTOM_A },
	{ tileMaskConstants::TOP_AND_RIGHT, tileConstants::GRASS_TILLED_TOP_AND_RIGHT_A },
	{ tileMaskConstants::BOTTOM_AND_LEFT, tileConstants::GRASS_TILLED_BOTTOM_AND_LEFT_A},
	{ tileMaskConstants::BOTTOM_AND_RIGHT, tileConstants::GRASS_TILLED_BOTTOM_AND_RIGHT_A },
	{ tileMaskConstants::TOP_AND_LEFT, tileConstants::GRASS_TILLED_TOP_AND_LEFT_A },
	{ tileMaskConstants::TOP_LEFT_AND_BOTTOM_LEFT, tileConstants::GRASS_TILLED_TOP_LEFT_AND_BOTTOM_LEFT_A },
	{ tileMaskConstants::TOP_RIGHT_AND_BOTTOM_RIGHT, tileConstants::GRASS_TILLED_TOP_RIGHT_AND_BOTTOM_RIGHT_A},
	{ tileMaskConstants::RIGHT_AND_LEFT, tileConstants::GRASS_TILLED_RIGHT_AND_LEFT_A},	
	{tileMaskConstants::TOP_AND_LEFT_AND_BOTTOM, tileConstants::GRASS_TILLED_TOP_AND_LEFT_AND_BOTTOM_A},
	{tileMaskConstants::ALL_SIDES, tileConstants::GRASS_TILLED_ALL_SIDES_A},
	{tileMaskConstants::ALL_CARDINAL_SIDES, tileConstants::GRASS_TILLED_ALL_SIDES_A},
	{tileMaskConstants::TOP_AND_BOTTOM_LEFT_AND_BOTTOM_RIGHT, tileConstants::TOP_AND_BOTTOM_LEFT_AND_BOTTOM_RIGHT_A},
	{tileMaskConstants::ALL_CORNERS, tileConstants::ALL_CORNERS_A},
	{tileMaskConstants::BOTTOM_CORNERS, tileConstants::BOTTOM_CORNERS_A},
	{tileMaskConstants::TOP_CORNERS, tileConstants::TOP_CORNERS_A}

};

const std::unordered_map<int, int> TILLED_MASK_B = {
	{ tileMaskConstants::TOP,          tileConstants::GRASS_TILLED_TOP_B },
	{ tileMaskConstants::RIGHT,        tileConstants::GRASS_TILLED_RIGHT_B },
	{ tileMaskConstants::BOTTOM,       tileConstants::GRASS_TILLED_BOTTOM_B },
	{ tileMaskConstants::LEFT,         tileConstants::GRASS_TILLED_LEFT_B },

	{ tileMaskConstants::TOP_LEFT,     tileConstants::GRASS_TILLED_TOP_LEFT_B },
	{ tileMaskConstants::TOP_RIGHT,    tileConstants::GRASS_TILLED_TOP_RIGHT_B },
	{ tileMaskConstants::BOTTOM_RIGHT, tileConstants::GRASS_TILLED_BOTTOM_RIGHT_B },
	{ tileMaskConstants::BOTTOM_LEFT,  tileConstants::GRASS_TILLED_BOTTOM_LEFT_B },
	{ tileMaskConstants::TOP_AND_BOTTOM, tileConstants::GRASS_TILLED_TOP_BOTTOM_B },
	{ tileMaskConstants::TOP_AND_RIGHT, tileConstants::GRASS_TILLED_TOP_AND_RIGHT_B },
	{ tileMaskConstants::BOTTOM_AND_LEFT, tileConstants::GRASS_TILLED_BOTTOM_AND_LEFT_B },
	{ tileMaskConstants::BOTTOM_AND_RIGHT, tileConstants::GRASS_TILLED_BOTTOM_AND_RIGHT_B },
	{ tileMaskConstants::TOP_AND_LEFT, tileConstants::GRASS_TILLED_TOP_AND_LEFT_B },
	{ tileMaskConstants::TOP_LEFT_AND_BOTTOM_LEFT, tileConstants::GRASS_TILLED_TOP_LEFT_AND_BOTTOM_LEFT_B },
	{ tileMaskConstants::TOP_RIGHT_AND_BOTTOM_RIGHT, tileConstants::GRASS_TILLED_TOP_RIGHT_AND_BOTTOM_RIGHT_B},
	{ tileMaskConstants::RIGHT_AND_LEFT, tileConstants::GRASS_TILLED_RIGHT_AND_LEFT_B },
	{tileMaskConstants::TOP_AND_LEFT_AND_BOTTOM, tileConstants::GRASS_TILLED_TOP_AND_LEFT_AND_BOTTOM_B},
	{tileMaskConstants::ALL_SIDES, tileConstants::GRASS_TILLED_ALL_SIDES_B},
	{tileMaskConstants::ALL_CARDINAL_SIDES, tileConstants::GRASS_TILLED_ALL_SIDES_B},
	{tileMaskConstants::TOP_AND_BOTTOM_LEFT_AND_BOTTOM_RIGHT, tileConstants::TOP_AND_BOTTOM_LEFT_AND_BOTTOM_RIGHT_B},
	{tileMaskConstants::ALL_CORNERS, tileConstants::ALL_CORNERS_B},
	{tileMaskConstants::BOTTOM_CORNERS, tileConstants::BOTTOM_CORNERS_B},
	{tileMaskConstants::TOP_CORNERS, tileConstants::TOP_CORNERS_B}





};	

		bool isTilled(const Vector2& coord);

	public:
		World();
		~World();

		void addChunk(const std::string& chunkPath);
		std::unordered_map<ChunkCoord, Chunk, ChunkCoordHash>& chunks();
		const std::unordered_map<ChunkCoord, Chunk, ChunkCoordHash>& chunks() const;

		Tile* tileAt(const Vector2& selectedTile);

		void refreshTilesArea(const Vector2& selectedTile);

};
