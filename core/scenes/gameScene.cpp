#include "gameScene.h"
#include "scene.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Keyboard.hpp>
#include "../constants/gameConstants.h"

GameScene::GameScene(GameEngine* gameEngine, const std::string& chunkPath) : Scene(gameEngine), startChunkPath(chunkPath), worldRenderer(this->m_world)
{
	this->m_world.addChunk(this->startChunkPath);
}

GameScene::~GameScene()
{
	
}

void GameScene::init()
{
	this->configureActions();
}

#pragma region "Core Loop"

void GameScene::update()
{
	this->render();
}

void GameScene::render()
{
	sf::RenderWindow &window = this->engine()->window();
	window.clear();

	this->worldRenderer.draw(window, this->engine()->getAssets());

	window.display();
}


#pragma region "Action Systems"

void GameScene::configureActions()
{
	this->registerAction(sf::Keyboard::Escape, actionConstants::CLOSE_GAME_ACT);
}

void GameScene::sDoAction(Action& action)
{
	this->startAction(action);
	this->endAction(action);
}

void GameScene::startAction(Action& action)
{
	if (action.type() == actionConstants::START_ACT)
	{
		if (action.name() == actionConstants::CLOSE_GAME_ACT)
		{
			this->engine()->window().close();
		}
	}
}

void GameScene::endAction(Action& action)
{
	if (action.type() == actionConstants::END_ACT)
	{

	}
}
