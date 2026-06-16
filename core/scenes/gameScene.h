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
#include "../systems/selectionSystem.h"
#include <memory>
#include "SFML/Graphics/View.hpp"
#include "../systems/mouseSystem.h"
#include "../systems/interactionSystem.h"
#include "../item/gameData.h"
#include "../systems/inventorySystem.h"
#include "../systems/hotbarSystem.h"
#include "../systems/heldItemSystem.h"
#include "../systems/plantGrowthSystem.h"
#include "../spawners/particleSpawner.h"
#include "../systems/particleSystem.h"
#include "../systems/soundSystem.h"
#include "../systems/footStepSystem.h"

class GameScene : public Scene
{
	private:
		sf::View m_cameraView;

		std::shared_ptr<Entity> player;
		std::shared_ptr<Entity> mouse;

		std::shared_ptr<Entity> tempTool;
		std::shared_ptr<Entity> tempSeed;
		
		World m_world;
		GameData m_gameData;

		std::string startChunkPath;
		WorldRenderer worldRenderer;

		AnimationSystem animationSystem;
		ShadowSystem shadowSystem;
		CameraSystem cameraSystem;
		PlayerControlSystem playerControlSystem;
		MovementSystem movementSystem;
		InputSystem inputSystem;
		MouseSystem mouseSystem;
		SelectionSystem selectionSystem;
		InteractionSystem interactionSystem;
		InventorySystem inventorySystem;
		HotbarSystem hotbarSystem;
		HeldItemSystem heldItemSystem;
		PlantGrowthSystem plantGrowthSystem;
		ParticleSystem particleSystem;
		SoundSystem soundSystem;
		FootStepSystem footStepSystem;

		ParticleSpawner particleSpawner;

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
