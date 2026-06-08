#pragma once

#include <string>
#include <system_error>
enum class ItemType
{
	Seed,
	Crop,
	Tool,
	None
};

class ItemDefinition
{
	private:
		int m_id;
		std::string m_name;
		std::string m_displayName;
		ItemType m_type;
		int m_maxStack;
		std::string m_spriteKey;
		std::string m_plantId;
		int m_tilesetIndex;

	public:
		ItemDefinition(const int id, const std::string& name, const std::string& displayName, ItemType type, int maxStack, const std::string& spriteKey, const std::string& plantId, int tilesetIdx);

		const int id() const;
		const std::string& name() const;
		ItemType type() const;
		int maxStack() const;
		int tilesetIndex() const;
		const std::string& displayName() const;
		const std::string& spriteKey() const;
		const std::string& plantId() const;

};
