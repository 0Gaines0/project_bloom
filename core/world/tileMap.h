#pragma once
#include <SFML/Graphics/Export.hpp>
#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Graphics/PrimitiveType.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RenderStates.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Transformable.hpp>
#include <SFML/Graphics/Vertex.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <cstdint>
#include <functional>
#include <unordered_set>
#include <vector>
#include "../io/fileIO.h"

class TileMap : public sf::Drawable, public sf::Transformable
{
	private:
		sf::VertexArray m_vertices;
		sf::Texture* m_tileset;
		int m_tileSize;
		int m_width;
		int m_height;
		FileIO io;
		std::vector<std::vector<int>> m_tileMap;
		std::unordered_set<int> solidTiles;
		std::vector<std::vector<uint8_t>> m_solid;

		int tileSize;

		void drawCollisionDebug(sf::RenderTarget& target) const;

		struct Batch {
        		sf::Texture* texture;     // atlas to bind
        		sf::VertexArray verts;    // quads for that atlas
        		Batch() : texture(nullptr), verts(sf::Quads) {}
    		};
		std::vector<Batch> m_batches;    

	public:
		TileMap();
		bool load(sf::Texture* tileset, int tileSize, const std::string& levelPath);

		    bool loadTMJ(
        		const std::string& tmjPath,
        		const std::vector<std::string>& renderLayers,
        		const std::string& collisionLayerName,
        		const std::function<sf::Texture*(const std::string& tilesetSource)>& tilesetTextureOf
    			);




		bool isSolidTile(int tileX, int tileY) const;

		void setTile(int x, int y, int tileID);
		int getTileID(int x, int y);
		int getTileSize();

		int getWidth() const;
		int getHeight() const;
		void setSmooth(bool smooth);
	protected:
		virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
