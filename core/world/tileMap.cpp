#include "tileMap.h"
#include <SFML/Graphics/PrimitiveType.hpp>
#include <SFML/Graphics/RenderStates.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Vertex.hpp>
#include <SFML/System/Vector2.hpp>
#include <cstdint>
#include <iostream>
#include <nlohmann/json_fwd.hpp>
#include <vector>
#include "../constants/gameConstants.h"
#include <fstream>
#include "nlohmann/json.hpp"
#include <climits>
using nlohmann::json;

TileMap::TileMap()
{
	this->io = FileIO();
	this->solidTiles = {
	};

};

bool TileMap::load(sf::Texture* tileset, int tileSize, const std::string& levelPath)
{
	this->tileSize = tileSize;
	this->m_tileMap = this->io.readLevelFileIn(levelPath);
	this->m_tileset = tileset;
	this->m_tileSize = tileSize;
	this->m_height = this->m_tileMap.size();
	this->m_width = this->m_tileMap[0].size();

	this->m_vertices.setPrimitiveType(sf::Quads);
	this->m_vertices.resize(this->m_width * this->m_height * 4);

	for (int y = 0; y < this->m_height; y++)
	{
		for (int x = 0; x < this->m_width; x++)
		{
			int tileNumber = this->m_tileMap[y][x];

			int tu = tileNumber % (this->m_tileset->getSize().x / tileSize);
			int tv = tileNumber / (this->m_tileset->getSize().x / tileSize);

			sf::Vertex* quad = &this->m_vertices[(x+y*this->m_width) * 4];

			quad[0].position = sf::Vector2f(x * tileSize, y * tileSize);
            		quad[1].position = sf::Vector2f((x + 1) * tileSize, y * tileSize);
            		quad[2].position = sf::Vector2f((x + 1) * tileSize, (y + 1) * tileSize);
            		quad[3].position = sf::Vector2f(x * tileSize, (y + 1) * tileSize);

            		quad[0].texCoords = sf::Vector2f(tu * tileSize, tv * tileSize);
            		quad[1].texCoords = sf::Vector2f((tu + 1) * tileSize, tv * tileSize);
            		quad[2].texCoords = sf::Vector2f((tu + 1) * tileSize, (tv + 1) * tileSize);
            		quad[3].texCoords = sf::Vector2f(tu * tileSize, (tv + 1) * tileSize);

		}
	}
	
	return true;
}

void TileMap::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    states.transform *= getTransform();
    for (const auto& b : m_batches) {
        states.texture = b.texture;
        target.draw(b.verts, states);
    }
}


void TileMap::drawCollisionDebug(sf::RenderTarget& target) const
{
    if (m_solid.empty()) return;
    const int ts = m_tileSize; // map tile size (32)
    sf::VertexArray va(sf::Quads);
    va.clear();

    // semi-transparent brown
    auto addQuad = [&](float x, float y) {
        sf::Color c(255, 64, 0, 90);
        sf::Vertex v0({x,        y       }, c);
        sf::Vertex v1({x + ts,   y       }, c);
        sf::Vertex v2({x + ts,   y + ts  }, c);
        sf::Vertex v3({x,        y + ts  }, c);
        va.append(v0); va.append(v1); va.append(v2); va.append(v3);
    };

    for (int y = 0; y < m_height; ++y)
        for (int x = 0; x < m_width; ++x)
            if (m_solid[y][x]) addQuad(float(x*ts), float(y*ts));

    sf::RenderStates rs; rs.texture = nullptr; // solid color
    target.draw(va, rs);
}


bool TileMap::isSolidTile(int x, int y) const
{

	if (x < 0 || y < 0 || x >= this->m_width || y >= this->m_height)
	{
		return false;
	}
	if (this->m_solid.empty())
	{
		return false;
	}
	return this->m_solid[y][x] != 0;

}

void TileMap::setTile(int x, int y, int tileID)
{
	this->m_tileMap[y][x] = tileID;

	int tu = tileID % (this->m_tileset->getSize().x / this->m_tileSize);
	int tv = tileID / (this->m_tileset->getSize().x / this->m_tileSize);

	sf::Vertex* quad = &this->m_vertices[(x + y * this->m_width) * 4];

	quad[0].texCoords = sf::Vector2f(tu * m_tileSize, tv * m_tileSize);
    	quad[1].texCoords = sf::Vector2f((tu + 1) * m_tileSize, tv * m_tileSize);
    	quad[2].texCoords = sf::Vector2f((tu + 1) * m_tileSize, (tv + 1) * m_tileSize);
    	quad[3].texCoords = sf::Vector2f(tu * m_tileSize, (tv + 1) * m_tileSize);
}

int TileMap::getTileID(int x, int y)
{
	return this->m_tileMap[y][x];
}

int TileMap::getTileSize()
{
	return this->tileSize;
}

int TileMap::getWidth() const
{
	return this->m_width;
}

int TileMap::getHeight() const
{
	return this->m_height;
}

void TileMap::setSmooth(bool smooth)
{
	this->m_tileset->setSmooth(smooth);
}

static inline uint32_t clearFlip(uint32_t gid) {
    const uint32_t H=0x80000000u, V=0x40000000u, D=0x20000000u;
    return gid & ~(H|V|D);
}

bool TileMap::loadTMJ(
    const std::string& tmjPath,
    const std::vector<std::string>& renderLayers,
    const std::string& collisionLayerName,
    const std::function<sf::Texture*(const std::string& tilesetSource)>& tilesetTextureOf
) {
    // Reset
    m_batches.clear();
    m_vertices.clear(); // legacy (unused now)
    m_tileMap.clear();

    // Read TMJ
    std::ifstream in(tmjPath);
    if (!in) { std::cerr << "TileMap: cannot open " << tmjPath << "\n"; return false; }
    json j; try { in >> j; } catch (const std::exception& e) {
        std::cerr << "TileMap: JSON parse error: " << e.what() << "\n"; return false;
    }

    // Map grid
    const int mapTileW = j.value("tilewidth", 32);
    const int mapTileH = j.value("tileheight", 32);
    m_width  = j.value("width", 0);
    m_height = j.value("height", 0);
    if (m_width <= 0 || m_height <= 0) { std::cerr << "TileMap: invalid map size\n"; return false; }
    m_tileSize = mapTileW; // step/grid size for world coords
    tileSize   = mapTileW;

    // --- Collect tileset infos (supports multiple tilesets) ---
   // --- Collect tileset infos (supports multiple tilesets) ---
struct TS {
    int firstgid = 1;
    int tileW = 0;        // set later from TMJ or mapTileW
    int tileH = 0;        // set later from TMJ or mapTileH
    int spacing = 0;
    int margin  = 0;
    int columns = 0;      // computed from texture
    sf::Texture* tex = nullptr;
    std::string source;
};

std::vector<TS> sets;

if (j.contains("tilesets") && j["tilesets"].is_array()) {
    for (const auto& ts : j["tilesets"]) {
        TS t;
        t.firstgid = ts.value("firstgid", 1);
        t.tileW    = ts.value("tilewidth",  mapTileW);   // <- use mapTileW here
        t.tileH    = ts.value("tileheight", mapTileH);   // <- and mapTileH here
        t.spacing  = ts.value("spacing",    0);
        t.margin   = ts.value("margin",     0);
        t.source   = ts.value("source",     "");         // e.g. "../tiles/oak_forest.tsx"
        t.tex      = tilesetTextureOf ? tilesetTextureOf(t.source) : nullptr;

        if (t.tex) {
            const int texW = static_cast<int>(t.tex->getSize().x);
            // columns from atlas width w/ spacing & margin
            t.columns = (t.tileW + t.spacing) > 0
                      ? ((texW - 2 * t.margin + t.spacing) / (t.tileW + t.spacing))
                      : 0;
        }
        sets.push_back(std::move(t));
    }
}

    // Sort tilesets by firstgid to compute ranges [firstgid, nextFirstgid)
    std::sort(sets.begin(), sets.end(),
              [](const TS& a, const TS& b){ return a.firstgid < b.firstgid; });

    auto findTilesetForGid = [&](int gid)->int {
        int idx = -1;
        for (size_t i = 0; i < sets.size(); ++i) {
            int a = sets[i].firstgid;
            int b = (i + 1 < sets.size()) ? sets[i+1].firstgid : INT_MAX;
            if (gid >= a && gid < b) { idx = (int)i; break; }
        }
        return idx;
    };

    // --- Build collision grid from a named tilelayer ---
    m_solid.assign(m_height, std::vector<uint8_t>(m_width, 0));
    if (j.contains("layers") && j["layers"].is_array() && !collisionLayerName.empty()) {
        for (const auto& L : j["layers"]) {
            if (L.value("type","") == "tilelayer" && L.value("name","") == collisionLayerName) {
                const auto& data = L["data"];
                if (!(data.is_array() && (int)data.size() == m_width*m_height)) break;
                for (int y = 0; y < m_height; ++y)
                    for (int x = 0; x < m_width; ++x) {
                        int i = x + y * m_width;
                        uint32_t raw = 0; try { raw = data[i].get<uint32_t>(); } catch (...) {}
                        if (clearFlip(raw) != 0) m_solid[y][x] = 1;
                    }
                break; // only one collision layer
            }
        }
    }

    // --- Build render batches for each requested layer ---
    // We create (or reuse) one batch per tileset texture.
    // Map: texture* -> batch index
    std::map<sf::Texture*, int> batchIndex;

    auto batchFor = [&](sf::Texture* tex)->int {
        auto it = batchIndex.find(tex);
        if (it != batchIndex.end()) return it->second;
        Batch b; b.texture = tex;
        b.verts.setPrimitiveType(sf::Quads);
        int idx = (int)m_batches.size();
        m_batches.push_back(std::move(b));
        batchIndex[tex] = idx;
        return idx;
    };

    if (!j.contains("layers") || !j["layers"].is_array()) {
        std::cerr << "TileMap: TMJ has no layers[]\n"; return false;
    }

    // Helper to check if a layer is in the list to render
    auto shouldDraw = [&](const std::string& name)->bool {
        if (renderLayers.empty()) return true;         // draw all if none specified
        return std::find(renderLayers.begin(), renderLayers.end(), name) != renderLayers.end();
    };

    for (const auto& L : j["layers"]) {
        if (L.value("type","") != "tilelayer") continue;
        const std::string lname = L.value("name", "");
        if (!shouldDraw(lname)) continue;

        const auto& data = L["data"];
        if (!(data.is_array() && (int)data.size() == m_width*m_height)) continue;

        for (int y = 0; y < m_height; ++y) {
            for (int x = 0; x < m_width; ++x) {
                int i = x + y * m_width;
                uint32_t raw = 0; try { raw = data[i].get<uint32_t>(); } catch (...) {}
                const uint32_t gid = clearFlip(raw);
                if (gid == 0) continue;

                const int tsIdx = findTilesetForGid((int)gid);
                if (tsIdx < 0) continue;

                TS& ts = sets[tsIdx];
                if (!ts.tex || ts.columns <= 0) continue;

                const int local = (int)gid - ts.firstgid;
                const int tu = (ts.columns > 0) ? (local % ts.columns) : 0;
                const int tv = (ts.columns > 0) ? (local / ts.columns) : 0;

                const float px = float(x * mapTileW);
                const float py = float(y * mapTileH);

                const float u0 = float(ts.margin + tu * (ts.tileW + ts.spacing));
                const float v0 = float(ts.margin + tv * (ts.tileH + ts.spacing));

                int bidx = batchFor(ts.tex);
                auto& va = m_batches[bidx].verts;

                va.append(sf::Vertex({ px,              py              }, sf::Vector2f(u0,              v0)));
                va.append(sf::Vertex({ px + mapTileW,   py              }, sf::Vector2f(u0 + ts.tileW,   v0)));
                va.append(sf::Vertex({ px + mapTileW,   py + mapTileH   }, sf::Vector2f(u0 + ts.tileW,   v0 + ts.tileH)));
                va.append(sf::Vertex({ px,              py + mapTileH   }, sf::Vector2f(u0,              v0 + ts.tileH)));
            }
        }
    }

    return true;
}

