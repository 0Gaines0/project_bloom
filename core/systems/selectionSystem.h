#pragma once

#include "../arthmitic/vector2.h"
#include "../components/cInput.h"

class SelectionSystem
{
	private:
		Vector2 m_selectedTile;
		bool m_hasSelection;

	public: 
		SelectionSystem();

		void update(CInput& input, const Vector2& hoveredTile);
		
		const Vector2& selectedTile() const;
		const bool hasSelection() const;
};
