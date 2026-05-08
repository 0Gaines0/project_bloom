#pragma once
#include <vector>
#include "tile.h"
#include "../arthmitic/vector2.h"

class Chunk
{
	private:
		Vector2 m_coordinate;
		int m_width; 
		int m_height;
		std::vector<Tile> m_tiles;
		bool m_modified;

	public:
		Chunk(int height, int width, const Vector2& coordinate, const std::vector<Tile>& tiles);
		~Chunk();

		const Vector2 coordinate() const;
		int width();
		int height();
		const int width() const;
		const int height() const;
		std::vector<Tile>& tiles();
		const std::vector<Tile>& tiles() const;


		bool inBounds(int localX, int localY) const;

		Tile& tileAt(int localX, int localY);
		const Tile& tileAt(int localX, int localY) const;

		bool modified() const;
		void markModified();
		void clearModified();
};

