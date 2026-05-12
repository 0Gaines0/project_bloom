#pragma once

#include "../arthmitic/vector2.h"
#include <memory>
#include "../builders/entityBuilder.h"
#include "../entity.h"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Graphics/View.hpp"
#include "../managers/entityManager.h"

class MouseSystem
{
	private:
		Vector2 m_worldPosition;
		Vector2 m_hoveredTileCoord;

	public:
		MouseSystem();


		void init(EntityManager& manager, EntityBuilder& builder, std::shared_ptr<Entity>& mouseEntity);

		void update(sf::RenderWindow& window, const sf::View& cameraView, std::shared_ptr<Entity> mouseEntity);

		const Vector2& worldPosition() const;
		const Vector2& hoveredTileCoord() const;


};
