#include "itemDefinition.h"
#include <string>

ItemDefinition::ItemDefinition(const int id, const std::string& name, const std::string& displayName,ItemType type, int maxStack, const std::string& spriteKey, const std::string& plantId,  int tilesetIdx)
{
	this->m_id = id;
	this->m_name = name;
	this->m_displayName = displayName;
	this->m_type = type;
	this->m_maxStack = maxStack;
	this->m_spriteKey = spriteKey;
	this->m_tilesetIndex = tilesetIdx;
	this->m_plantId = plantId;
}

const int ItemDefinition::id() const
{
	return this->m_id;
}

const std::string& ItemDefinition::name() const
{
	return this->m_name;
}

ItemType ItemDefinition::type() const
{
	return this->m_type;
}

int ItemDefinition::maxStack() const
{
	return this->m_maxStack;
}

int ItemDefinition::tilesetIndex() const
{
	return this->m_tilesetIndex;
}

const std::string& ItemDefinition::displayName() const 
{
	return this->m_displayName;
}

const std::string& ItemDefinition::spriteKey() const
{
	return this->m_spriteKey;
}


const std::string& ItemDefinition::plantId() const
{
	return this->m_plantId;
}
