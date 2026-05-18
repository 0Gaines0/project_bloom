#include "gameEngine.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <ctime>
#include <iostream>
#include <memory>
#include <string>
#include "../constants/windowConstants.h"
#include "../scenes/gameScene.h"
#include "../constants/gameConstants.h"


GameEngine::GameEngine()
{
	this->init();
}

void GameEngine::init()
{
	this->m_currentFrame = 0;
	this->m_window.create(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), WINDOW_TITLE);
	this->m_window.setFramerateLimit(FRAME_RATE_LIMIT);
	this->assets = Assets("assets/");	
	this->assets.loadAllTextures();
	this->configureScenes();
}


void GameEngine::run()
{
	this->running = true;
	sf::Clock clock;
	float deltaTime;
	while (this->isRunning())
	{
		deltaTime = clock.restart().asSeconds();
		this->m_currentFrame++;
		this->m_window.setMouseCursorVisible(false);
		this->update(deltaTime);
	}
}

bool GameEngine::isRunning()
{
	return this->m_window.isOpen();
}

void GameEngine::update(float deltaTime)
{
		this->sUserInput();
		this->currentScene()->update(deltaTime);
}

void GameEngine::quit()
{

}

void GameEngine::changeScene(const std::string& sceneName, std::shared_ptr<Scene> scene, bool endCurrentScene)
{
	this->m_currentScene = sceneName;
	scene->init();
}

std::shared_ptr<Scene> GameEngine::currentScene()
{
	return this->scenes[this->m_currentScene];
}


Assets& GameEngine::getAssets()
{
	return this->assets;
}

sf::RenderWindow& GameEngine::window()
{
	return this->m_window;
}

void GameEngine::sUserInput()
{
	sf::Event event;
	while (this->m_window.pollEvent(event))
	{

		if (event.type == sf::Event::MouseWheelScrolled)
		{
			if (event.mouseWheelScroll.delta > 0)
			{
				this->currentScene()->doAction(
					Action(actionConstants::SCROLL_WHEEL_UP_ACT, actionConstants::START_ACT)
				);
			}
			else if (event.mouseWheelScroll.delta < 0)
			{
				this->currentScene()->doAction(
					Action(actionConstants::SCROLL_WHEEL_DOWN_ACT, actionConstants::START_ACT)
				);
			}

			continue;
		}

	if (
	event.type == sf::Event::KeyPressed ||
	event.type == sf::Event::KeyReleased ||
	event.type == sf::Event::MouseButtonPressed ||
	event.type == sf::Event::MouseButtonReleased
)
{
	int inputCode = -1;

	if (
		event.type == sf::Event::KeyPressed ||
		event.type == sf::Event::KeyReleased
	)
	{
		inputCode = event.key.code;
	}
	else
	{
		inputCode = event.mouseButton.button + engineConstants::MOUSE_EVENT_OFFSET;
	}

	if (
		this->currentScene()->getActionMap().find(inputCode) ==
		this->currentScene()->getActionMap().end()
	)
	{
		continue;
	}

	const std::string actionType =
		(
			event.type == sf::Event::KeyPressed ||
			event.type == sf::Event::MouseButtonPressed
		)
		? "START"
		: "END";

	this->currentScene()->doAction(
			Action(
				this->currentScene()->getActionMap().at(inputCode),
				actionType
			)
		);
	}

	this->handleCloseWindow(event);	

	}

}

void GameEngine::handleCloseWindow(const sf::Event& event)
{
	if (event.type == sf::Event::Closed)
	{
		this->m_window.close();
	}
}


void GameEngine::configureScenes()
{
	this->scenes.insert({sceneConstants::GAME_SCENE, std::make_shared<GameScene>(this, levelConstants::BASE_CHUNK_PATH)});
	this->changeScene(sceneConstants::GAME_SCENE, this->scenes.at(sceneConstants::GAME_SCENE), false);
}

int GameEngine::currentFrame()
{
	return this->m_currentFrame;
}


