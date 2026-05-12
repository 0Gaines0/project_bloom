#include "selectionSystem.h"
#include <iostream>

SelectionSystem::SelectionSystem()
{}

void SelectionSystem::update(CInput& input, const Vector2& hoveredTile)
{
	if (input.selectedPressed)
	{
		this->m_selectedTile = hoveredTile;
		this->m_hasSelection = true;
		input.selectedPressed = false;
	}
}

const Vector2& SelectionSystem::selectedTile() const
{
	return this->m_selectedTile;
}

const bool SelectionSystem::hasSelection() const 
{
	return this->m_hasSelection;
}
