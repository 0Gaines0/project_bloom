#include "gameScene.h"
#include "scene.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>
#include <iostream>
#include "../constants/gameConstants.h"
#include "../components/cInput.h"
#include "../components/cTower.h"

GameScene::GameScene(GameEngine* gameEngine, const std::string& chunkPath) : Scene(gameEngine), startChunkPath(chunkPath), worldRenderer(this->m_world)
{
	this->engine()->window().setMouseCursorVisible(false);
	this->m_world.addChunk(this->startChunkPath);
}

GameScene::~GameScene()
{
	
}

void GameScene::init()
{
	this->player = this->entityManager().addEntity(entityTypeConstants::PLAYER_ENTITY_TYPE);
	this->entityBuilder().buildPlayer(this->player);
	this->cameraSystem.init(this->m_cameraView);
	this->mouseSystem.init(this->entityManager(), this->entityBuilder(), this->mouse);
	this->m_gameData.load();
	this->configureActions();

	this->entityTestingSetUp(this->entityManager(), this->entityBuilder());
}

void GameScene::entityTestingSetUp(EntityManager& manager, EntityBuilder& builder)
{
this->tempTool = this->entityManager().addEntity(entityTypeConstants::TOOL_ENTITY_TYPE);
	this->entityBuilder().buildTool(Vector2(17,17), itemConstants::HOE_TOOL_ID, this->tempTool, this->m_gameData.items());

	this->tempSeed = this->entityManager().addEntity(entityTypeConstants::SEED_ENTITY_TYPE);
	this->entityBuilder().buildSeed(this->tempSeed, animationConstants::CARROT_SEED);

	this->tempTower = this->entityManager().addEntity(entityTypeConstants::TOWER_ENTITY_TYPE);
	this->entityBuilder().buildTower(this->tempTower, Vector2(20,20), animationConstants::TOWER_BASE);

	this->tempTowerWeapon = this->entityManager().addEntity(entityTypeConstants::TOWER_WEAPON_ENTITY_TYPE);
	this->entityBuilder().buildTowerWeapon(tempTowerWeapon, this->tempTower->getComponent<CTransform>().position, animationConstants::TOWER_WEAPON, this->tempTower->id());

	this->tempTower->getComponent<CTower>().weaponEntityId = this->tempTowerWeapon->id();

	this->tempEnemy = this->entityManager().addEntity(entityTypeConstants::ENEMY_ENTITY_TYPE);
	this->entityBuilder().buildEnemy(this->tempEnemy, Vector2(20,10), animationConstants::SLIME_DOWN);
}

#pragma region "Core Loop"

void GameScene::update(float deltaTime)
{
	this->entityManager().update();
	this->mouseSystem.update(this->engine()->window(), this->m_cameraView, this->mouse);
	this->playerControlSystem.update(this->player);
	this->hotbarSystem.update(this->player->getComponent<CInput>(), this->player->getComponent<CInventory>(), this->player->getComponent<CEquippedItem>());
	this->selectionSystem.update(this->player->getComponent<CInput>(), this->mouseSystem.hoveredTileCoord());
	this->interactionSystem.update(this->player->getComponent<CInput>(), this->mouseSystem.hoveredTileCoord(), this->m_world, this->entityManager(), this->player, this->m_gameData.items(), this->m_gameData.plants(), this->entityBuilder(), deltaTime, this->particleSpawner, this->soundSystem, this->engine()->getAssets());
	this->characterMovementSystem.update(this->entityManager(), deltaTime);
	this->towerTargetSystem.update(this->entityManager());
	this->towerAttackSystem.update(this->entityManager(), this->entityBuilder(), deltaTime);
	this->towerWeaponSystem.update(this->entityManager(), deltaTime);
	this->projectileSystem.update(this->entityManager(), this->entityBuilder(), deltaTime);
	this->footStepSystem.update(this->entityManager(), this->soundSystem, this->engine()->getAssets(), deltaTime);
	this->soundSystem.update(this->engine()->getAssets());
	this->plantGrowthSystem.update(this->entityManager(), deltaTime);
	this->particleSystem.update(this->entityManager(), deltaTime);
	this->animationSystem.update(this->entityManager(), this->engine()->getAssets(), deltaTime);
	this->cameraSystem.update(this->m_cameraView, this->player);

	this->tempEnemy->getComponent<CTransform>().position.y += .2;
	this->tempEnemy->getComponent<CTransform>().position.x += .002;


	this->render();
}

void GameScene::render()
{
	sf::RenderWindow &window = this->engine()->window();
	window.clear();

	window.setView(this->m_cameraView);

	this->worldRenderer.draw(window, this->engine()->getAssets());
	this->shadowSystem.draw(window, this->entityManager(), this->engine()->getAssets());
	this->animationSystem.draw(window, this->entityManager());
	this->heldItemSystem.draw(window, this->m_gameData.items(), this->engine()->getAssets(), this->player);

	window.setView(window.getDefaultView());

	inventorySystem.draw(window, this->m_gameData.items(), this->engine()->getAssets(), this->player->getComponent<CInventory>(), this->player->getComponent<CEquippedItem>());

	window.display();
}


#pragma region "Action Systems"

void GameScene::configureActions()
{
	this->registerAction(sf::Keyboard::Escape, actionConstants::CLOSE_GAME_ACT);
	this->registerAction(sf::Keyboard::W, actionConstants::MOVE_UP_ACT);
	this->registerAction(sf::Keyboard::S, actionConstants::MOVE_DOWN_ACT);
	this->registerAction(sf::Keyboard::D, actionConstants::MOVE_RIGHT_ACT);
	this->registerAction(sf::Keyboard::A, actionConstants::MOVE_LEFT_ACT);
	this->registerAction(sf::Keyboard::E, actionConstants::INTERACTION_ACT);


	this->registerAction(sf::Mouse::Button::Left + engineConstants::MOUSE_EVENT_OFFSET, actionConstants::SELECT_ACT);
}

void GameScene::sDoAction(Action& action)
{
	this->startAction(action);
	this->endAction(action);
}

void GameScene::startAction(Action& action)
{
	if (action.type() == actionConstants::START_ACT)
	{
		this->inputSystem.handleAction(action, this->player);
		if (action.name() == actionConstants::CLOSE_GAME_ACT)
		{
			this->engine()->window().close();
		}
	}
}

void GameScene::endAction(Action& action)
{
	if (action.type() == actionConstants::END_ACT)
	{
		this->inputSystem.handleAction(action, this->player);
	}
}
