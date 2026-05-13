#include "worldRenderer.h"
#include "tileDefinition.h"
#include "worldEnums.h"
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <cstdlib>
#include <iostream>
#include "../constants/gameConstants.h"

WorldRenderer::WorldRenderer(const World& world) : m_world(world)
{
}

WorldRenderer::~WorldRenderer()
{
}

void WorldRenderer::draw(sf::RenderWindow& win, Assets& asset)
{
	sf::Texture* tilesetTexture = asset.getTexture(tileConstants::TILESET_TEXTURE).get();
	sf::Sprite sprite;
	sprite.setTexture(*tilesetTexture);

	const int tileSize = tileConstants::TILE_SIZE;
	const int tilesetColumns = tilesetTexture->getSize().x / tileSize;

	const TileDefinition* definition = nullptr;
	for (const auto& pair : this->m_world.chunks())
	{
		const Chunk& chunk = pair.second;
		const ChunkCoord& coord = pair.first;
		for (int localY = 0; localY < chunk.height(); localY++)
		{
			for (int localX = 0; localX < chunk.width(); localX++)
			{
				const Tile& tile = chunk.tileAt(localX, localY);
				definition = tile.definition();
				if (!definition)
				{
					std::cout << "TILE DEFINITION NOT FOUND FOR TILE" << std::endl;
					continue;
				}
				int tileSetIndex = definition->tilesetIndex();
				if (tileSetIndex == tileConstants::GRASS_A_DEFAULT)
				{
					tileSetIndex = this->weightedRandom(tileConstants::GRASS_A_VARIANTS, tileConstants::GRASS_A_DISTRIBUTION);
				}
				else if (tileSetIndex == tileConstants::GRASS_B_DEFAULT)
				{
					tileSetIndex = this->weightedRandom(tileConstants::GRASS_B_VARIANTS, tileConstants::GRASS_B_DISTRIBUTION);
				}
				int tilesetX = tileSetIndex % tilesetColumns;
				int tilesetY = tileSetIndex / tilesetColumns;
				
				sprite.setTextureRect(sf::IntRect(
							tilesetX * tileSize,
							tilesetY * tileSize,
							tileSize,
							tileSize
							));

				int worldTileX = coord.x * chunk.width() + localX;
				int worldTileY = coord.y * chunk.height() + localY;

				sprite.setPosition(
						worldTileX * tileSize,
						worldTileY * tileSize
						);

				win.draw(sprite);

			}
		}
	}
	
}


int WorldRenderer::weightedRandom(const std::vector<int>& values, const std::vector<int>& weights)
{
	int totalWeight = 0;

	for (int weight : weights)
	{
		totalWeight += weight;
	}

	int randomValue = rand() % totalWeight;

	int cumulativeWeight = 0;

	for (size_t i = 0; i < values.size(); i++)
	{
		cumulativeWeight += weights[i];

		if (randomValue < cumulativeWeight)
		{
			return values[i];
		}
	}

	return values[0];
}
