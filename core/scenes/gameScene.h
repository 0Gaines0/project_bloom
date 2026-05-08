#pragma once

#include "scene.h"
#include "../engine/gameEngine.h"
#include "../world/world.h"
#include "../world/worldRenderer.h"

class GameScene : public Scene
{
	private:
		std::string startChunkPath;
		
		World m_world;
		
		WorldRenderer worldRenderer;

		void startAction(Action& action);
		void endAction(Action& action);
		
		void configureActions();
	
	public:
		GameScene(GameEngine* engine, const std::string& levelPath);
		~GameScene();

		void init() override;
		void update() override;
		void sDoAction(Action &action) override;
		void render() override;
};
