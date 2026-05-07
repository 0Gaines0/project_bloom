#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <typeindex>
#include <unordered_map>
#include <utility>
#include "components/iComponent.h"

class Entity
{
	private:
		size_t m_id;
		std::string m_type;
		bool active;

		std::unordered_map<std::type_index, std::shared_ptr<IComponent>> components;


		Entity(const size_t id, const std::string& type);

	public:
		friend class EntityManager;
	
		template<typename T, typename... Args>
		void addComponent(Args&&... args)
		{
			this->components[typeid(T)] = std::make_shared<T>(std::forward<Args>(args)...);
		}
		

		template<typename T>
		bool hasComponent()
		{
			return this->components.find(typeid(T)) != this->components.end();
		}

		template<typename T>
		T& getComponent()
		{
			return *std::static_pointer_cast<T>(this->components.at(typeid(T)));
		}

		template<typename T>
		void removeComponent()
		{
			this->components.erase(typeid(T));
		}


		size_t id() const;
		const std::string& type() const;
		bool isActive() const;
		void deactivate();
};
