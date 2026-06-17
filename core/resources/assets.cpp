#include "assets.h"
#include "animation.h"
#include "musicTrack.h"
#include "sfxSound.h"
#include <SFML/Graphics/Texture.hpp>
#include <algorithm>
#include <cctype>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

Assets::Assets()
{

}

Assets::Assets(const std::string& topLevelPath)
{
	this->basePath = topLevelPath;
	this->io = FileIO(this->basePath + "config/asset_config.txt");
}

void Assets::loadAllTextures()
{
	std::vector<std::string> splitVec;
	for (auto line : this->io.getConfigData())
	{
		this->splitOnSpace(splitVec, line);
		if (this->contains(line, "TEXTURE"))
		{
			this->addTexture(splitVec[1], splitVec[2]);
		}
		else if (this->contains(line, "ANIMATION"))
		{
			this->addAnimation(splitVec[1], Animation(splitVec[1], this->getTexture(splitVec[1]), std::stoi(splitVec[2]), std::stoi(splitVec[3]), std::stoi(splitVec[4])));
		}
		else if (this->contains(line, "FONT"))
		{
			this->addFont(splitVec[1], splitVec[2]);
		}
		else if (this->contains(line, "SOUND"))
		{
			this->addSound(splitVec[1], splitVec[2], std::stof(splitVec[3]));
		}
		else if (this->contains(line, "MUSIC"))
		{
			this->addMusicTrack(splitVec[1], splitVec[2], std::stof(splitVec[3]));
		}
		else 
		{
		}
		std::cout << "LOADED " << splitVec[0] << ": " << splitVec[1] << std::endl;
	}
}

bool Assets::contains(const std::string& fullStr, const std::string& subStr)
{
	return fullStr.find(subStr) != std::string::npos;
}

void Assets::splitOnSpace(std::vector<std::string>& splitVec, const std::string& str)
{
	splitVec.clear();
	std::string temp;
	std::stringstream stream(str);
	while (std::getline(stream, temp, ' '))
	{
		splitVec.push_back(temp);
	}
}

void Assets::addTexture(const std::string& name, const std::string& subPath)
{
	auto texture = std::make_shared<sf::Texture>();
	if (!texture->loadFromFile(this->basePath + subPath))
	{
		std::cout << "ERROR: Could not load texture..." << std::endl;
	}
	texture->setSmooth(false);
	std::string upperName = name;
	std::transform(upperName.begin(), upperName.end(), upperName.begin(), ::toupper);

	this->textures.insert({upperName, texture});
}

std::shared_ptr<Animation> Assets::addAnimation(const std::string& name, Animation animation)
{
	std::string upperName = name;
	std::transform(upperName.begin(), upperName.end(), upperName.begin(), ::toupper);
	auto ptr = std::make_shared<Animation>(animation);
	this->animations.insert({upperName, ptr});
	return ptr;
}

std::map<std::string, std::shared_ptr<sf::Texture>> Assets::getTextures() const
{
	return this->textures;
}

std::shared_ptr<sf::Texture> Assets::getTexture(const std::string& name)
{
	auto iterator = this->textures.find(name);
	return iterator->second;
}

std::map<std::string, std::shared_ptr<Animation>> Assets::getAnimations() const
{
	return this->animations;
}

std::shared_ptr<Animation> Assets::getAnimation(const std::string& name)
{
	auto iterator = this->animations.find(name);
	return iterator->second;
}


void Assets::addFont(const std::string& name, const std::string& subPath)
{
	auto font = std::make_shared<sf::Font>();

	if (!font->loadFromFile(this->basePath + subPath))
	{
		std::cout << "ERROR: Could not load font: " << name << std::endl;
	}

	std::string upperName = name;
	std::transform(upperName.begin(), upperName.end(), upperName.begin(), ::toupper);

	this->fonts.insert({upperName, font});
}


std::shared_ptr<sf::Font> Assets::getFont(const std::string& name)
{
	auto it = this->fonts.find(name);

	if (it == this->fonts.end())
	{
		std::cout << "FONT NOT FOUND: " << name << std::endl;
		return nullptr;
	}
	
	return it->second;
}

void Assets::addSound(const std::string& name, const std::string& subPath, const float volume)
{
	auto soundBuffer = std::make_shared<sf::SoundBuffer>();
	auto sfxSound = std::make_shared<SFXSound>(soundBuffer, volume);

	if (!soundBuffer->loadFromFile(this->basePath + subPath))
	{
		std::cout << "ERROR: Could not load sound: " << name << std::endl;
		return;
	}

	std::string upperName = name;
	std::transform(
		upperName.begin(),
		upperName.end(),
		upperName.begin(),
		::toupper
	);

	this->soundBuffers.insert({ upperName, sfxSound });
}

std::shared_ptr<SFXSound> Assets::getSound(const std::string& name)
{
	std::string upperName = name;
	std::transform(
		upperName.begin(),
		upperName.end(),
		upperName.begin(),
		::toupper
	);

	auto it = this->soundBuffers.find(upperName);

	if (it == this->soundBuffers.end())
	{
		std::cout << "SOUND NOT FOUND: " << name << std::endl;
		return nullptr;
	}

	return it->second;
}


void Assets::addMusicTrack(const std::string& name, const std::string& subPath, const float volume)
{
	auto sfxSound = std::make_shared<MusicTrack>(name,this->basePath + subPath,volume);

	std::string upperName = name;
	std::transform(
		upperName.begin(),
		upperName.end(),
		upperName.begin(),
		::toupper
	);

	this->musicTracks.insert({ upperName, sfxSound });
}

std::shared_ptr<MusicTrack> Assets::getMusicTrack(const std::string& name)
{
	std::string upperName = name;
	std::transform(
		upperName.begin(),
		upperName.end(),
		upperName.begin(),
		::toupper
	);

	auto it = this->musicTracks.find(upperName);

	if (it == this->musicTracks.end())
	{
		std::cout << "MUSIC NOT FOUND: " << name << std::endl;
		return nullptr;
	}

	return it->second;
}


std::map<std::string, std::shared_ptr<MusicTrack>> Assets::getMusicTracks() const
{
	return this->musicTracks;
}
