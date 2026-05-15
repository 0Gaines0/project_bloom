#pragma once

#include <memory>
#include "../entity.h"
#include "../resources/assets.h"
#include "../components/cTransform.h"

class EntityBuilder
{

	private:
		Assets assets;

		std::shared_ptr<Animation> configureAnimation(const std::string animationName, const CTransform& transform, const AnimationMode mode);

	public:
		EntityBuilder();
		EntityBuilder(Assets& assets);
		void buildPlayer(std::shared_ptr<Entity> e);
		void buildMouse(std::shared_ptr<Entity> e);


};
