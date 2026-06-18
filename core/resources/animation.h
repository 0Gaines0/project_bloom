#pragma once
#include <SFML/Graphics/RenderStates.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/System/Vector2.hpp>
#include <memory>
#include <string>
#include "../arthmitic/vector2.h"

enum class AnimationMode
{
	LOOPING,
	ONESHOT,
	MANUAL
};

class Animation
{
	private:
		static constexpr int FRAMEWIDTH = 64;
		static constexpr int FRAMEHEIGHT = 64;
		sf::Sprite m_sprite;
		int frameCount;
		int currentFrame;
		int speed;
		int m_frameIndex;
		Vector2 m_size;
		std::string m_name;
		float m_elapsedTime;
		
		float animationFrame;
		bool m_repeat;

		AnimationMode m_mode = AnimationMode::LOOPING;
	public:
		Animation();
		Animation(const std::string& name, std::shared_ptr<sf::Texture> texture, int frames, int speed, bool repeat);


		void reset();
		bool repeat() const;
		void setRepeat(bool repeat);
		bool finished() const;
		int frameIndex() const;
		void setFrame(int framesIndex);

		void update(float deltaTime);
		bool hasEnded();
		const std::string& name() const;
		Vector2& size();
		sf::Sprite& sprite();
		const int getCurrentFrame() const;

		const AnimationMode mode() const;
		void setMode(AnimationMode mode);

		int getFrameCount() const;
};
