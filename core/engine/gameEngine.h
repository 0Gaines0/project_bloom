#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include "../resources/assets.h"
#include "../scenes/scene.h"
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Window.hpp>
#include <map>
#include <memory>
#include <string>

class GameEngine
{

	private:
		std::map<std::string, std::shared_ptr<Scene>> scenes;
		sf::RenderWindow m_window;
		Assets assets;
		std::string m_currentScene;
		bool running;
		int m_currentFrame;

		void init();
		std::shared_ptr<Scene> currentScene();

		void handleCloseWindow(const sf::Event& event);
		
		bool isRunning();
		
		void configureScenes();

	public:
		GameEngine();

		void run();
		void update(float dt);
		void quit();
		
		void changeScene(const std::string& sceneName, std::shared_ptr<Scene> scene, bool endCurrentScene);
		Assets& getAssets();

		sf::RenderWindow& window();
		void sUserInput();
		int currentFrame();



};
