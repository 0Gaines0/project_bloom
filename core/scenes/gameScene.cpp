#include "gameScene.h"
#include "scene.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Keyboard.hpp>
#include "../constants/gameConstants.h"
#include "../components/cInput.h"

GameScene::GameScene(GameEngine* gameEngine, const std::string& chunkPath) : Scene(gameEngine), startChunkPath(chunkPath), worldRenderer(this->m_world)
{
	this->m_world.addChunk(this->startChunkPath);
}

GameScene::~GameScene()
{
	
}

void GameScene::init()
{
	this->player = this->entityManager().addEntity(entityTypeConstants::PLAYER_ENTITY_TYPE);
	this->entityBuilder().buildPlayer(this->player);
	this->cameraSystem.init(this->m_cameraView);
	this->configureActions();
}

#pragma region "Core Loop"

void GameScene::update(float deltaTime)
{
	this->entityManager().update();
	this->playerControlSystem.update(this->player);
	this->movementSystem.update(this->entityManager(), deltaTime);
	this->animationSystem.update(this->entityManager(), this->engine()->getAssets(), deltaTime);
	this->cameraSystem.update(this->m_cameraView, this->player);
	this->render();
}

void GameScene::render()
{
	sf::RenderWindow &window = this->engine()->window();
	window.clear();

	window.setView(this->m_cameraView);

	this->worldRenderer.draw(window, this->engine()->getAssets());
	this->animationSystem.draw(window, this->entityManager());
	this->shadowSystem.draw(window, this->entityManager(), this->engine()->getAssets());

	window.setView(window.getDefaultView());

	window.display();
}


#pragma region "Action Systems"

void GameScene::configureActions()
{
	this->registerAction(sf::Keyboard::Escape, actionConstants::CLOSE_GAME_ACT);
	this->registerAction(sf::Keyboard::W, actionConstants::MOVE_UP_ACT);
	this->registerAction(sf::Keyboard::S, actionConstants::MOVE_DOWN_ACT);
	this->registerAction(sf::Keyboard::D, actionConstants::MOVE_RIGHT_ACT);
	this->registerAction(sf::Keyboard::A, actionConstants::MOVE_LEFT_ACT);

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
		this->inputSystem.handleAction(action, this->player);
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
		this->inputSystem.handleAction(action, this->player);
	}
}
