#include "scene.h"
#include <iostream>
#include <map>
#include "../engine/gameEngine.h"


Scene::Scene(GameEngine* engine)
{
	this->m_engine = engine;
	this->builder = EntityBuilder(this->m_engine->getAssets());
}

void Scene::simulate(int sim)
{

}

void Scene::doAction(Action action)
{
	this->sDoAction(action);
}

void Scene::registerAction(int keyCode, const std::string& actionName)
{
	this->actionMap.insert({keyCode, actionName});
}

std::map<int, std::string>& Scene::getActionMap()
{
	return this->actionMap;
}

GameEngine* Scene::engine() 
{
	return this->m_engine;
}

EntityManager& Scene::entityManager()
{
	return this->entities;
}

EntityBuilder& Scene::entityBuilder()
{
	return this->builder;
}
