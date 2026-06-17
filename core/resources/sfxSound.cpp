#include "sfxSound.h"
#include <SFML/Audio/SoundBuffer.hpp>
#include <memory>



SFXSound::SFXSound(std::shared_ptr<sf::SoundBuffer> soundBuffer, const float volume)
{
	this->m_soundBuffer = soundBuffer;
	this->m_volume = volume;
}

std::shared_ptr<sf::SoundBuffer> SFXSound::soundBuffer() const 
{
	return this->m_soundBuffer;
}

float SFXSound::volume() const
{
	return this->m_volume;
}

void SFXSound::setVolume(const float volume)
{
	this->m_volume = volume;
}
