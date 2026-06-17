#pragma once

#include "../resources/assets.h"
#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/Music.hpp>
#include <string>
#include <vector>


class SoundSystem
{
	private:
		std::vector<sf::Sound> activeSounds;
		sf::Music m_backgroundMusic;

		void randomlySelectBackgroundMusic(Assets& assets);
	public:
		SoundSystem();
		
		void play(const std::string& soundKey, Assets& assets);
		void update(Assets& assets);
};
