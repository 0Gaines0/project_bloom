#pragma once

#include <SFML/Graphics/Texture.hpp>
#include "../io/fileIO.h"
#include "animation.h"

#include <map>
#include <memory>
#include <string>
#include <vector>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#include "sfxSound.h"
#include "musicTrack.h"

class Assets
{

	private:
		std::map<std::string, std::shared_ptr<sf::Texture>> textures;
		std::map<std::string, std::shared_ptr<Animation>> animations;
		std::map<std::string, std::shared_ptr<sf::Font>> fonts;
		std::map<std::string, std::shared_ptr<SFXSound>> soundBuffers;
		std::map<std::string, std::shared_ptr<MusicTrack>> musicTracks;
		std::string basePath;
		
		FileIO io;
		bool contains(const std::string& fullStr, const std::string& subStr);
		void splitOnSpace(std::vector<std::string>& splitVec, const std::string& str);

	public:
		Assets();
		Assets(const std::string& topLevelPath);

		void loadAllTextures();

		void addTexture(const std::string& name, const std::string& subPath);
		std::shared_ptr<Animation> addAnimation(const std::string& name, Animation animation);

		std::shared_ptr<sf::Texture> getTexture(const std::string& name);
		std::shared_ptr<Animation> getAnimation(const std::string& name);

		std::map<std::string, std::shared_ptr<sf::Texture>> getTextures() const;
		std::map<std::string, std::shared_ptr<Animation>> getAnimations() const;

		void addFont(const std::string& name, const std::string& subPath);
		std::shared_ptr<sf::Font> getFont(const std::string& name);

		void addSound(const std::string& name, const std::string& subPath, const float volume);
		std::shared_ptr<SFXSound> getSound(const std::string& name);

		void addMusicTrack(const std::string& name, const std::string& subPath, const float volume);
		std::shared_ptr<MusicTrack> getMusicTrack(const std::string& name);

		std::map<std::string, std::shared_ptr<MusicTrack>> getMusicTracks() const;



};
