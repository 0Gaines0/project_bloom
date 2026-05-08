#include "chunk.h"
#include <vector>

Chunk::Chunk(int height, int width, const Vector2& coordinate, const std::vector<Tile>& tiles)
{
	this->m_tiles = tiles;
	this->m_height = height;
	this->m_width = width;
	this->m_coordinate = coordinate;
	this->m_modified = false;
}

Chunk::~Chunk()
{

}

const Vector2 Chunk::coordinate() const
{
	return this->m_coordinate;
}

int Chunk::width() 
{
	return this->m_width;
}

int Chunk::height()
{
	return this->m_height;
}

const int Chunk::width() const
{
	return this->m_width;
}

const int Chunk::height() const
{
	return this->m_height;
}

std::vector<Tile>& Chunk::tiles()
{
	return this->m_tiles;
}

const std::vector<Tile>& Chunk::tiles() const
{
	return this->m_tiles;
}

bool Chunk::inBounds(int localX, int localY) const
{
	bool xIntersect = localX >= 0 && localX < this->m_width;
	bool yIntersect = localY >= 0 && localY < this->m_height;
	return xIntersect && yIntersect;
}

Tile& Chunk::tileAt(int localX, int localY)
{
	return this->m_tiles[localY * this->width() + localX];
}

const Tile& Chunk::tileAt(int localX, int localY) const
{
	return this->m_tiles[localY * this->m_width + localX];
}

bool Chunk::modified() const
{
	return this->m_modified;
}

void Chunk::markModified()
{
	this->m_modified = true;
}

void Chunk::clearModified()
{
	this->m_modified = false;
}

