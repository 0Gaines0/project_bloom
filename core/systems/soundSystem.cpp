#include "soundSystem.h"
#include <algorithm>
#include <iostream>

SoundSystem::SoundSystem()
{}

void SoundSystem::play(const std::string& soundKey, Assets& assets)
{
	auto buffer = assets.getSoundBuffer(soundKey);

	if (!buffer)
	{
		return;
	}

	this->activeSounds.emplace_back();

	sf::Sound& sound = this->activeSounds.back();
	sound.setBuffer(*buffer);
	sound.setVolume(15.f);
	sound.play();
}

void SoundSystem::update()
{
	this->activeSounds.erase(
			std::remove_if(
				this->activeSounds.begin(),
				this->activeSounds.end(),
				[](const sf::Sound& sound)
				{
					return sound.getStatus() == sf::Sound::Stopped;
				}
				),
				this->activeSounds.end()
			);
	
}
