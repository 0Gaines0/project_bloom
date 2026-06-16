#pragma once



#include <string>
class PlantDefinition
{
	private:
		std::string m_id;
		std::string m_displayName;
		std::string m_animationKey;
		std::string m_harvestItemId;

		int m_growthTier;
		int m_finalStage;
		int m_harvestAmount;

		float m_timePerStage;

		std::string m_seedItemId;
		int m_seedReturnAmount;


	public:
		PlantDefinition(
		const std::string& id,
		const std::string& displayName,
		const std::string& animationKey,
		const std::string& harvestItemId,
		int growthTier,
		int finalStage,
		int harvestAmount,
		float timePerStage,
		const std::string& seedItemId,
		int seedReturnAmount
		);

		const std::string& id() const;
		const std::string& displayName() const;
		const std::string& animationKey() const;
		const std::string& harvestItemId() const;

		int growthTier() const;
		int finalStage() const;
		int harvestAmount() const;

		float timePerStage() const;

		const std::string seedItemId() const;
		int seedReturnAmount() const;



};
