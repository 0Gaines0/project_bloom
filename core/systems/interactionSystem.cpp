#include "interactionSystem.h"
#include <algorithm>
#include <execution>
#include <iostream>
#include <memory>
#include <string>
#include "../components/cPickup.h"
#include "../components/cTransform.h"
#include "../util/util.h"
#include "../components/cInventory.h"
#include "../components/cEquippedItem.h"
#include "../components/cCropGrowth.h"
#include "../components/cInteractionAnimation.h"
#include "soundSystem.h"
#include "../constants/gameConstants.h"

InteractionSystem::InteractionSystem()
{}

void InteractionSystem::update(CInput& input, const Vector2& selectedTile, World& world, EntityManager& manager, std::shared_ptr<Entity> actor, const ItemDefinitionRegistry& itemRegistry, const PlantDefinitionRegistry& plantRegistry,  EntityBuilder& builder, const float deltaTime, ParticleSpawner& particleSpawner, SoundSystem& soundSystem, Assets& assets)
{
	this->tillingAnimation(actor, deltaTime);
	this->harvestingAnimation(actor, deltaTime);
	this->plantingAnimation(actor, deltaTime);

	if (!input.interactPressed)
	{
		return;
	}

	if (this->tryPickUp(selectedTile, manager, actor))
	{
		soundSystem.play(sfxConstants::PICK_UP_ITEM, assets);
		this->resetInteract(input);
		return;
	}

	if (this->tryTill(selectedTile, world, actor, itemRegistry, particleSpawner, manager,builder))
	{
		soundSystem.play(sfxConstants::TILLING_DIRT, assets);
		this->resetInteract(input);
		return;
	}

	if (this->tryPlant(selectedTile, world, actor, itemRegistry, plantRegistry, builder, manager, particleSpawner))
	{
		soundSystem.play(sfxConstants::PLANTING_SEED, assets);
		this->resetInteract(input);
		return;
	}

	if (this->tryHarvest(selectedTile, world, actor, manager, plantRegistry, particleSpawner, builder))
	{
		soundSystem.play(sfxConstants::HARVEST_PLANT, assets);
		this->resetInteract(input);
		return;
	}

}

bool InteractionSystem::tryTill(const Vector2& selectedTile, World& world, std::shared_ptr<Entity> actor, const ItemDefinitionRegistry& itemRegistry, ParticleSpawner& particleSpawner, EntityManager& manager, EntityBuilder& builder)
{
	auto* tile = world.tileAt(selectedTile);
	CEquippedItem& equippedItem = actor->getComponent<CEquippedItem>();

	if (equippedItem.itemId != itemConstants::HOE_TOOL_ID)
	{
		return false;
	}

	if (tile && tile->tillable() && !tile->tilled())
	{
		tile->setTilled(true);
		world.refreshTilesArea(selectedTile);

		CInteractionAnimation& interactionAnimation = actor->getComponent<CInteractionAnimation>();

		interactionAnimation.tilling = true;
		interactionAnimation.tillingElapsedTime = 0.f;

		particleSpawner.spawnTillingParticles(util::tileToWorldCenter(selectedTile), manager, builder);

		return true;
	}

	return false;
}

bool InteractionSystem::tryPickUp(const Vector2& selectedTile, EntityManager& manager, std::shared_ptr<Entity> actor)
{
	for (auto& e : manager.getEntitiesOfType<CPickup>())
	{
		CTransform& eTransform = e->getComponent<CTransform>();
		Vector2 entityTile = util::worldToTile(eTransform.position);

		if (selectedTile == entityTile)
		{
			CPickup& ePickup = e->getComponent<CPickup>();
			CInventory& playerInventory = actor->getComponent<CInventory>(); 
			playerInventory.items[ePickup.itemId] += ePickup.quantity;

			bool alreadyInHotbar =
			std::find(
				playerInventory.hotbarSlots.begin(),
				playerInventory.hotbarSlots.end(),
				ePickup.itemId
			) != playerInventory.hotbarSlots.end();

			if (!alreadyInHotbar)
			{
				for (std::string& slot : playerInventory.hotbarSlots)
				{
					if (slot.empty())
					{
						slot = ePickup.itemId;
						break;
					}
				}
			}
			
			e->deactivate();

			return true;
		}
	}

	return false;
}


bool InteractionSystem::tryPlant(const Vector2& selectedTile, World& world, std::shared_ptr<Entity> actor, const ItemDefinitionRegistry& itemRegistry, const PlantDefinitionRegistry& plantRegistry,  EntityBuilder& builder, EntityManager& manager, ParticleSpawner& particleSpawner)
{
	auto* tile = world.tileAt(selectedTile);
	if (!tile)
	{
		return false;
	}
	if (!tile->tilled())
	{
		return false;
	}
	if (tile->occupied())
	{
		return false;
	}

	CInventory& cInventory = actor->getComponent<CInventory>();
	CEquippedItem& equipped = actor->getComponent<CEquippedItem>();

	if (equipped.itemId.empty())
	{
		return false;
	}

	if (cInventory.items[equipped.itemId] <= 0)
	{
		cInventory.items.erase(equipped.itemId);
		equipped.itemId.erase();
		return false;
	}

	const ItemDefinition* itemDef =
	itemRegistry.definitionFromId(
		std::stoi(equipped.itemId)
	);

	if (!itemDef || itemDef->type() != ItemType::Seed)
	{
		return false;
	}


	const PlantDefinition* plantDef =
	plantRegistry.definitionFromId(
			itemDef->plantId()
	);

	if (!plantDef)
	{
		return false;
	}

	std::shared_ptr<Entity> crop = manager.addEntity(entityTypeConstants::CROP_ENTITY_TYPE);
	builder.buildCrop(selectedTile, itemDef->plantId(), crop, itemRegistry, plantRegistry);

	if (!crop)
	{
		return false;
	}

	cInventory.items[equipped.itemId]--;

	tile->setOccupied(true);
	tile->setOccupyingEntityId(crop->id());

	if (cInventory.items[equipped.itemId] <= 0)
	{
		cInventory.items.erase(equipped.itemId);
		equipped.itemId.erase();
		cInventory.hotbarSlots[equipped.selectedSlot].erase();
	}

	CInteractionAnimation& interactionAnimation = actor->getComponent<CInteractionAnimation>();
		interactionAnimation.planting = true;
		interactionAnimation.plantingElapsedTime = 0.f;
	 	particleSpawner.spawnPlantingParticles(animationConstants::PLANT_PARTICLE, util::tileToWorldCenter(selectedTile), manager, builder);



	return true;

}

bool InteractionSystem::tryHarvest(const Vector2& selectedTile, World& world, std::shared_ptr<Entity> actor, EntityManager& manager, const PlantDefinitionRegistry& plantRegistry, ParticleSpawner& particleSpawner, EntityBuilder& builder)
{
	auto* tile = world.tileAt(selectedTile);
	if (!tile || !tile->occupied())
	{
		return false;
	}

	auto crop = manager.getEntityById(tile->getOccupyingEntityId());
	if (!crop || !crop->hasComponent<CCropGrowth>())
	{
		return false;
	}

	CCropGrowth& growth = crop->getComponent<CCropGrowth>();
	if (!growth.readyToHarvest)
	{
		return false;
	}

	const PlantDefinition* plantDef = plantRegistry.definitionFromId(growth.cropId);
	if (!plantDef)
	{
		return false;
	}
	
	CInventory& inventory = actor->getComponent<CInventory>();

	const std::string harvestedItemId = plantDef->harvestItemId();
	inventory.items[harvestedItemId] += plantDef->harvestAmount();

	const std::string seedItemId = plantDef->seedItemId();
	if (!seedItemId.empty() && plantDef->seedReturnAmount() > 0)
	{
		inventory.items[seedItemId] += plantDef->seedReturnAmount();
	}

	this->addItemToHotbarIfMissing(inventory, harvestedItemId);
	this->addItemToHotbarIfMissing(inventory, seedItemId);
			
	crop->deactivate();

	tile->setOccupied(false);
	tile->setOccupyingEntityId(-1);

	CInteractionAnimation& interactionAnimation = actor->getComponent<CInteractionAnimation>();
		interactionAnimation.harvesting = true;
		interactionAnimation.harvestingElapsedTime = 0.f;
	 	particleSpawner.spawnHarvestingParticles(animationConstants::HARVEST_CARROT_PARTICLE, util::tileToWorldCenter(selectedTile), manager, builder);


	return true;
}


void InteractionSystem::resetInteract(CInput& input)
{
	input.interactPressed = false;
}

void InteractionSystem::addItemToHotbarIfMissing(CInventory& inventory, const std::string& itemId)
{
	if (itemId.empty())
	{
		return;
	}

	bool alreadyInHotbar =
		std::find(
			inventory.hotbarSlots.begin(),
			inventory.hotbarSlots.end(),
			itemId
		) != inventory.hotbarSlots.end();

	if (alreadyInHotbar)
	{
		return;
	}

	for (std::string& slot : inventory.hotbarSlots)
	{
		if (slot.empty())
		{
			slot = itemId;
			return;
		}
	}
}

void InteractionSystem::tillingAnimation(std::shared_ptr<Entity> actor, const float deltaTime)
{
	CInteractionAnimation& interactAnimation = actor->getComponent<CInteractionAnimation>();

	if (interactAnimation.tilling)
	{
		interactAnimation.tillingElapsedTime += deltaTime;
		if (interactAnimation.tillingElapsedTime >= interactAnimation.tillingDuration)
		{
			interactAnimation.tilling = false;
		}
	}

}

void InteractionSystem::harvestingAnimation(std::shared_ptr<Entity> actor, const float deltaTime)
{
	CInteractionAnimation& interactAnimation = actor->getComponent<CInteractionAnimation>();

	if (interactAnimation.harvesting)
	{
		interactAnimation.harvestingElapsedTime += deltaTime;
		if (interactAnimation.harvestingElapsedTime >= interactAnimation.harvestingDuration)
		{
			interactAnimation.harvesting = false;
		}
	}
}

void InteractionSystem::plantingAnimation(std::shared_ptr<Entity> actor, const float deltaTime)
{
	CInteractionAnimation& interactAnimation = actor->getComponent<CInteractionAnimation>();

	if (interactAnimation.planting)
	{
		interactAnimation.plantingElapsedTime += deltaTime;
		if (interactAnimation.plantingElapsedTime >= interactAnimation.plantingDuration)
		{
			interactAnimation.planting = false;
		}
	}
}
