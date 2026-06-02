#include "plantDefinition.h"

PlantDefinition::PlantDefinition(
	const std::string& id,
	const std::string& displayName,
	const std::string& animationKey,
	const std::string& harvestItemId,
	int growthTier,
	int finalStage,
	int harvestAmount,
	float timePerStage
)
	:
	m_id(id),
	m_displayName(displayName),
	m_animationKey(animationKey),
	m_harvestItemId(harvestItemId),
	m_growthTier(growthTier),
	m_finalStage(finalStage),
	m_harvestAmount(harvestAmount),
	m_timePerStage(timePerStage)
{
}

const std::string& PlantDefinition::id() const
{
	return this->m_id;
}

const std::string& PlantDefinition::displayName() const
{
	return this->m_displayName;
}

const std::string& PlantDefinition::animationKey() const
{
	return this->m_animationKey;
}

const std::string& PlantDefinition::harvestItemId() const
{
	return this->m_harvestItemId;
}

int PlantDefinition::growthTier() const
{
	return this->m_growthTier;
}

int PlantDefinition::finalStage() const
{
	return this->m_finalStage;
}

int PlantDefinition::harvestAmount() const
{
	return this->m_harvestAmount;
}

float PlantDefinition::timePerStage() const
{
	return this->m_timePerStage;
}
