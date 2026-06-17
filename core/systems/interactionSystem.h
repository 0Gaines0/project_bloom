#pragma once

#include "../components/cInput.h"
#include "../arthmitic/vector2.h"
#include "../world/world.h"
#include "../managers/entityManager.h"
#include <memory>
#include "../item/itemDefinitionRegistry.h"
#include "../item/plantDefinitionRegistry.h"
#include "../builders/entityBuilder.h"
#include "../spawners/particleSpawner.h"
#include "../components/cInventory.h"
#include "../systems/soundSystem.h"


class InteractionSystem
{
	private:
		bool tryTill(const Vector2& selectedTile, World& world, std::shared_ptr<Entity> actor, const ItemDefinitionRegistry& itemRegistry, ParticleSpawner& particleSpawner, EntityManager& manager, EntityBuilder& builder);
		bool tryPickUp(const Vector2& selectedTile, EntityManager& manager, std::shared_ptr<Entity> actor);

		bool tryPlant(const Vector2& selectedTile, World& world, std::shared_ptr<Entity> actor, const ItemDefinitionRegistry& itemRegistry, const PlantDefinitionRegistry& plantRegistry, EntityBuilder& builder,  EntityManager& manager, ParticleSpawner& particleSpawner);

		bool tryHarvest(const Vector2& selectedTile, World& world, std::shared_ptr<Entity> actor, EntityManager& manager, const PlantDefinitionRegistry& plantRegistry, ParticleSpawner& particleSpawner, EntityBuilder& builder);

		void resetInteract(CInput& input);


		void addItemToHotbarIfMissing(CInventory& inventory, const std::string& itemId);

		void tillingAnimation(std::shared_ptr<Entity> actor, const float deltaTime);
		void harvestingAnimation(std::shared_ptr<Entity> actor, const float deltaTime);
		void plantingAnimation(std::shared_ptr<Entity> actor, const float deltaTime);


	public:
		InteractionSystem();

		void update(CInput& input, const Vector2& selectedTile, World& world, EntityManager& manager,std::shared_ptr<Entity> actor, const ItemDefinitionRegistry& itemRegistry, const PlantDefinitionRegistry& plantRegistry,  EntityBuilder& builder, const float deltaTime, ParticleSpawner& particleSpawner, SoundSystem& soundSystem, Assets& assets);
};
