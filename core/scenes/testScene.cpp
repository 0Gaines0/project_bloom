#include "testScene.h"
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <cmath>
#include <cstdlib>
#include "../engine/gameEngine.h"
#include "../constants/gameConstants.h"
#include <SFML/Graphics.hpp>
#include <iostream>

TestScene::TestScene(GameEngine *engine, const std::string& levelPath) : Scene(engine)
{
	this->currentLevelPath = levelPath;
}

TestScene::~TestScene()
{

}

void TestScene::init()
{
	this->player = this->entityManager().addEntity(entityTypeConstants::PLAYER_ENTITY_TYPE);
	this->entityBuilder().buildPlayer(this->player);
	this->configureActions();
}


void TestScene::update(float deltaTime)
{
	this->entityManager().update();
	this->animationSystem.update(this->entityManager(), this->engine()->getAssets(), deltaTime);
	this->render();
}



void TestScene::render()
{
	sf::RenderWindow &win = this->engine()->window();
	win.clear();
	this->animationSystem.draw(win, this->entityManager());
	win.display();
}

void TestScene::sDoAction(Action& action)
{
	this->handleStartAction(action);
	this->handleEndAction(action);
}


void TestScene::handleStartAction(Action& action)
{
	// Handle user input begin here
	
	if (action.type() == actionConstants::START_ACT)
	{
		CInput& cInput = this->player->getComponent<CInput>();
		CState& cState = this->player->getComponent<CState>();
		if (action.name() == actionConstants::CLOSE_GAME_ACT)
		{
			this->engine()->window().close();
		}
		// EX
		// if (action.name() == characterConstants::PLAYER_WALK_UP)
		// {
		//	cState.state = characterConstants::PLAYER_WALK_UP;
		//	cInput.up = true;
		//}
		}
}

void TestScene::handleEndAction(Action& action)
{
	if (action.type() == actionConstants::END_ACT)
	{
		CInput& cInput = this->player->getComponent<CInput>();
		CState& cState = this->player->getComponent<CState>();
		// EX
		// if (action.name() == characterConstants::PLAYER_WALK_UP)
		// {
		//	cState.state = characterConstants::PLAYER_IDLE;
		//	cInput.up = false;
		// }
	}
}

void TestScene::configureActions()
{
	this->registerAction(sf::Keyboard::Escape, actionConstants::CLOSE_GAME_ACT);
}

