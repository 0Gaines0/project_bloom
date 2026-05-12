#include "mouseSystem.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>
#include <cmath>
#include <iostream>
#include <memory>
#include "../constants/gameConstants.h"
#include "SFML/Window/Mouse.hpp"
#include "../util/util.h"

MouseSystem::MouseSystem()
{}

void MouseSystem::init(EntityManager& manager, EntityBuilder& builder, std::shared_ptr<Entity>& mouseEntity)
{
	mouseEntity = manager.addEntity(entityTypeConstants::MOUSE_ENTITY_TYPE);
	builder.buildMouse(mouseEntity); 
}

void MouseSystem::update(sf::RenderWindow& window, const sf::View& cameraView, std::shared_ptr<Entity> e)
{
	if (!e || !e->hasComponent<CTransform>())
	{
		return;
	}

	sf::Vector2i pixelPos = sf::Mouse::getPosition(window);

	sf::Vector2f worldPos = window.mapPixelToCoords(pixelPos, cameraView);
	this->m_hoveredTileCoord.x =
	static_cast<int>(std::floor(worldPos.x / tileConstants::TILE_SIZE));

	this->m_hoveredTileCoord.y =
	static_cast<int>(std::floor(worldPos.y / tileConstants::TILE_SIZE));

	Vector2 worldCenterTile = util::tileToWorldCenter(this->m_hoveredTileCoord);

	e->getComponent<CTransform>().position = worldCenterTile;	
}

const Vector2& MouseSystem::worldPosition() const
{
	return this->m_worldPosition;
}

const Vector2& MouseSystem::hoveredTileCoord() const
{
	return this->m_hoveredTileCoord;
}

