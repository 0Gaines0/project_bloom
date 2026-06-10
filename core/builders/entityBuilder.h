#pragma once

#include <memory>
#include "../entity.h"
#include "../resources/assets.h"
#include "../components/cTransform.h"
#include "../world/world.h"
#include "../item/itemDefinitionRegistry.h"
#include "../item/plantDefinitionRegistry.h"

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

		void buildSeed(std::shared_ptr<Entity> e, const std::string& seedType);

		void buildCrop(const Vector2& position, const std::string& cropId, std::shared_ptr<Entity> e, const ItemDefinitionRegistry& itemRegistry, const PlantDefinitionRegistry& plantRegistry);

		void buildTool(const Vector2& position, const std::string& itemId, std::shared_ptr<Entity> actor, const ItemDefinitionRegistry& itemReg);

		void buildParticle(std::shared_ptr<Entity> particle, const Vector2& position, const Vector2& velocity, const std::string& particleStr, float gravity, float lifeTime);
};
