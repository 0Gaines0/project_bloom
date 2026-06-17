#pragma once

#include <SFML/Audio/SoundBuffer.hpp>
#include <memory>


class SFXSound
{
	private:
		std::shared_ptr<sf::SoundBuffer> m_soundBuffer;
		float m_volume;

	public:
		SFXSound(std::shared_ptr<sf::SoundBuffer> soundBuffer, const float volume);

		std::shared_ptr<sf::SoundBuffer> soundBuffer() const;
		
		float volume() const;
		void setVolume(const float volume);
};
