#include "entityManager.h"
#include <algorithm>
#include <memory>
#include <utility>
#include "../entity.h"

EntityManager::EntityManager()
{
	this->m_totalEntities = 0;
}

EntityManager::~EntityManager()
{

}

void EntityManager::update()
{
	for (auto e : this->m_entitiesToAdd)
	{
		this->m_entities.push_back(e);
		this->m_totalEntities++;
	}

	this->removeDeadEntities(this->m_entities);
	
	// Remove dead entities from map
	this->m_entitiesToAdd.clear();
}

const EntityVec & EntityManager::getEntities()
{
	return this->m_entities;
}

const EntityVec & EntityManager::getEntities(const std::string& type)
{
	return this->m_entityMap[type];
}

std::shared_ptr<Entity> EntityManager::getEntityById(size_t id)
{
	for (auto& e : this->m_entities)
	{
		if (e->id() == id)
		{
			return e;
		}
	}
	return nullptr;
}

std::shared_ptr<Entity> EntityManager::addEntity(const std::string& type)
{
	auto e = std::shared_ptr<Entity>(new Entity(this->m_totalEntities, type));
	this->m_totalEntities++;	
	this->m_entitiesToAdd.push_back(e);
	this->handleAddingToTaggedMap(e);
	this->handleConfiguringEntity(e);
	return e;
}

void EntityManager::handleConfiguringEntity(std::shared_ptr<Entity> e)
{

}


void EntityManager::handleAddingToTaggedMap(std::shared_ptr<Entity> e)
{
	auto entityItr = this->m_entityMap.find(e->type());
	if (entityItr != this->m_entityMap.end())
	{
		entityItr->second.push_back(e);
	}
	else 
	{
		EntityVec taggedVec;
		taggedVec.push_back(e);
		this->m_entityMap.insert(std::make_pair(e->type(), taggedVec));
	}
}

void EntityManager::removeDeadEntities(EntityVec &vec)
{
	vec.erase(
		std::remove_if(vec.begin(), vec.end(),
			[](const std::shared_ptr<Entity> e) { return !e->isActive(); }),
		vec.end());
	

}
