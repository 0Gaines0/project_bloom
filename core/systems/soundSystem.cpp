#include "soundSystem.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>

SoundSystem::SoundSystem()
{}

void SoundSystem::play(const std::string& soundKey, Assets& assets)
{
	auto sfxSound = assets.getSound(soundKey);

	if (!sfxSound)
	{
		return;
	}

	this->activeSounds.emplace_back();

	sf::Sound& sound = this->activeSounds.back();
	sound.setBuffer(*sfxSound->soundBuffer());
	sound.setVolume(sfxSound->volume());
	sound.play();

return;}

void SoundSystem::update(Assets& assets)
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

	if (this->m_backgroundMusic.getStatus() == sf::Music::Playing)
	{
		return;
	}
	const auto& musicTracks = assets.getMusicTracks();

	std::vector<const MusicTrack*> playlist;
	for (const auto& pair : musicTracks)
	{
		playlist.push_back(pair.second.get());
	}

	int index = rand() % playlist.size();
	const MusicTrack* track = playlist[index];

	this->m_backgroundMusic.openFromFile(track->path());
	this->m_backgroundMusic.setVolume(track->volume());
	this->m_backgroundMusic.play();
	
}



