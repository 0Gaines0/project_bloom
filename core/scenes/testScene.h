#pragma once

#include "scene.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <memory>
#include <string>
#include "../components/components.h"
#include "../world/tileMap.h"
#include "../systems/animationSystem.h"

class TestScene : public Scene
{
	private:
		std::string currentLevelPath;
		TileMap tileMap;

		AnimationSystem animationSystem;

		std::shared_ptr<Entity> player;

		void handleStartAction(Action& action);
		void handleEndAction(Action& action);

		void configureActions();

	public:
		TestScene(GameEngine *engine, const std::string& levelPath);
		~TestScene();

		void init() override;
		void update(float deltaTime) override;
		void sDoAction(Action& action) override;
		void render() override;

};

