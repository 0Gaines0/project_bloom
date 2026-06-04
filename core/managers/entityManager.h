#pragma once

#include <cstddef>
#include <map>
#include <memory>
#include <vector>
#include "../entity.h"

typedef std::vector<std::shared_ptr<Entity>> EntityVec;
typedef std::map<std::string, EntityVec> EntityMap;

class EntityManager
{

	private:
		EntityVec m_entities;
		EntityVec m_entitiesToAdd;
		EntityMap m_entityMap;
		size_t m_totalEntities;

		void handleAddingToTaggedMap(std::shared_ptr<Entity> e);
		void handleConfiguringEntity(std::shared_ptr<Entity> e);

	public:
		friend class Entity;
		EntityManager();
		~EntityManager();

		void update();

		std::shared_ptr<Entity> addEntity(const std::string& type);
		const EntityVec & getEntities();
		const EntityVec & getEntities(const std::string& type);
		std::shared_ptr<Entity> getEntityById(size_t id);

		void removeDeadEntities(EntityVec& vec);

		template<typename T>
		const EntityVec getEntitiesOfType()
		{
			EntityVec componentsVec;
			for (auto& e : this->m_entities)
			{
				if (e->hasComponent<T>())
				{
					componentsVec.push_back(e);
				}
			}
			return componentsVec;
		}


};
