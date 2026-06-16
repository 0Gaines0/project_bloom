#pragma once

#include "../resources/assets.h"
#include <SFML/Audio/Sound.hpp>
#include <string>
#include <vector>


class SoundSystem
{
	private:
		std::vector<sf::Sound> activeSounds;		

	public:
		SoundSystem();
		
		void play(const std::string& soundKey, Assets& assets);
		void update();
};
