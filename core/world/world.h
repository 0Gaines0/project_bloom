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

		const std::vector<Vector2> CARDINAL_OFFSETS = {
			Vector2(0, -1), // top
			Vector2(1, 0),  // right
			Vector2(0, 1),  // bottom
			Vector2(-1, 0),  // left
			Vector2 (-1,-1), // top left
			Vector2 (1,-1), // top right
			Vector2 (-1,1), // bottom left
			Vector2(1,1)	// bottom right
		};

		const std::unordered_map<Vector2, int, Vector2Hash> TILLED_EDGE_A = {
			{ Vector2(0, -1), tileConstants::GRASS_TILLED_TOP_A },
			{ Vector2(1, 0),  tileConstants::GRASS_TILLED_RIGHT_A   },
			{ Vector2(0, 1),  tileConstants::GRASS_TILLED_BOTTOM_A    },
			{ Vector2(-1, 0), tileConstants::GRASS_TILLED_LEFT_A  },
			{ Vector2(-1,-1), tileConstants::GRASS_TILLED_TOP_LEFT_A },
			{ Vector2(1,-1), tileConstants::GRASS_TILLED_TOP_RIGHT_A },
			{ Vector2(-1,1), tileConstants::GRASS_TILLED_BOTTOM_LEFT_A },
			{ Vector2(1,1), tileConstants::GRASS_TILLED_BOTTOM_RIGHT_A }
		};

		const std::unordered_map<Vector2, int, Vector2Hash> TILLED_EDGE_B = {
			{ Vector2(0, -1), tileConstants::GRASS_TILLED_TOP_B },
			{ Vector2(1, 0),  tileConstants::GRASS_TILLED_RIGHT_B   },
			{ Vector2(0, 1),  tileConstants::GRASS_TILLED_BOTTOM_B    },
			{ Vector2(-1, 0), tileConstants::GRASS_TILLED_LEFT_B  },
			{ Vector2(-1,-1), tileConstants::GRASS_TILLED_TOP_LEFT_B },
			{ Vector2(1,-1), tileConstants::GRASS_TILLED_TOP_RIGHT_B },
			{ Vector2(-1,1), tileConstants::GRASS_TILLED_BOTTOM_LEFT_B },
			{ Vector2(1,1), tileConstants::GRASS_TILLED_BOTTOM_RIGHT_B }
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
