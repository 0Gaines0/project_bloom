#pragma once
#include "../managers/entityManager.h"
#include "../actions/action.h"
#include <map>
#include <string>
#include "../builders/entityBuilder.h"

class GameEngine;

class Scene
{
	private:
		GameEngine * m_engine;
		EntityManager entities;
		EntityBuilder builder;

		int currentFrame;
		std::map<int, std::string> actionMap;
		bool paused; 
		bool hasEnded;

	public:
		Scene(GameEngine* engine);
	
		virtual void init() = 0;
		virtual void update(float deltaTime) = 0;
		virtual void sDoAction(Action& action) = 0;
		virtual void render() = 0;
	
		void simulate(int sim);
		void registerAction(int keyCode, const std::string& actionName);
	
		void doAction(Action action);
		std::map<int, std::string>& getActionMap();

		GameEngine* engine();
		EntityManager& entityManager();
		EntityBuilder& entityBuilder();





};
