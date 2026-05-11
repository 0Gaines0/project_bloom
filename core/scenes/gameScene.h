#pragma once

#include "scene.h"
#include "../engine/gameEngine.h"
#include "../world/world.h"
#include "../world/worldRenderer.h"
#include "../systems/animationSystem.h"
#include "../systems/shadowSystem.h"
#include "../systems/cameraSystem.h"
#include "../systems/playerControlSystem.h"
#include "../systems/movementSystem.h"
#include "../systems/inputSystem.h"
#include <memory>
#include "SFML/Graphics/View.hpp"

class GameScene : public Scene
{
	private:
		sf::View m_cameraView;

		std::shared_ptr<Entity> player;
		
		World m_world;
		std::string startChunkPath;

		WorldRenderer worldRenderer;

		AnimationSystem animationSystem;
		ShadowSystem shadowSystem;
		CameraSystem cameraSystem;
		PlayerControlSystem playerControlSystem;
		MovementSystem movementSystem;
		InputSystem inputSystem;

		void startAction(Action& action);
		void endAction(Action& action);
		
		void configureActions();
	
	public:
		GameScene(GameEngine* engine, const std::string& levelPath);
		~GameScene();

		void init() override;
		void update(float deltaTime) override;
		void sDoAction(Action &action) override;
		void render() override;
};
