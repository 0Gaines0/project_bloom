#include "animation.h"
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RenderStates.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <cmath>
#include <iostream>

Animation::Animation()
{

}

Animation::Animation(const std::string& name, std::shared_ptr<sf::Texture> text, int frames, int speed, bool repeat)
{
	this->frameCount = frames;
	this->currentFrame = 0;
	this->speed = speed;
	this->m_size = Vector2((float) text->getSize().x / this->frameCount, (float) text->getSize().y);
	this->m_name = name;
	this->m_sprite = sf::Sprite(*text);
	this->m_sprite.setOrigin(this->m_size.x / 2.0f, this->m_size.y / 2.0f);
	this->m_sprite.setTextureRect(sf::IntRect(std::floor(this->currentFrame) * this->m_size.x, 0, this->m_size.x, this->m_size.y));
	this->m_frameIndex = 0;
	this->m_repeat = repeat;
	this->m_elapsedTime = 0.f;
}

bool Animation::repeat() const
{
	return this->m_repeat;
}

void Animation::setRepeat(bool repeat) 
{
	this->m_repeat = repeat;
}

void Animation::reset()
{
	this->currentFrame = 0;
	this->m_frameIndex = 0;
}

void Animation::update(float deltaTime) 
{
	if (!this->m_repeat &&
		this->m_frameIndex >= this->frameCount - 1)
	{
		return;
	}

	this->m_elapsedTime += deltaTime;

	this->m_frameIndex =
		static_cast<int>(this->m_elapsedTime * this->speed);
	if (this->m_repeat)
	{
		this->m_frameIndex %= this->frameCount;
	}
	else if (this->m_frameIndex >= this->frameCount)
	{
		this->m_frameIndex = this->frameCount - 1;
	}

	sf::IntRect rect(
		static_cast<int>(std::floor(this->m_frameIndex * m_size.x)),
		0,
		static_cast<int>(m_size.x),
		static_cast<int>(m_size.y)
	);

	this->m_sprite.setTextureRect(rect);
}

bool Animation::finished() const
{
	return !this->m_repeat && this->m_frameIndex >= this->frameCount - 1;
}

int Animation::frameIndex() const
{
	return this->m_frameIndex;
}

bool Animation::hasEnded()
{
	return this->finished();
}

const std::string& Animation::name() const
{
	return this->m_name;
}

Vector2& Animation::size()
{
	return this->m_size;
}

sf::Sprite& Animation::sprite() 
{
	return this->m_sprite;
}

const int Animation::getCurrentFrame() const
{
	return this->currentFrame;
}
