#pragma once

#include <SFML/Graphics/Texture.hpp>
#include "../io/fileIO.h"
#include "animation.h"

#include <map>
#include <memory>
#include <string>
#include <vector>
class Assets
{

	private:
		std::map<std::string, std::shared_ptr<sf::Texture>> textures;
		std::map<std::string, std::shared_ptr<Animation>> animations;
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




};
