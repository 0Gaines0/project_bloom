#include "entity.h"

Entity::Entity(const size_t id, const std::string& type)
{
	this->m_id = id;
	this->m_type = type;
	this->active = true;
}

size_t Entity::id() const
{
	return this->m_id;
}

const std::string& Entity::type() const
{
	return this->m_type;
}

bool Entity::isActive() const
{
	return this->active;
}

void Entity::deactivate() 
{
	this->active = false;
}
