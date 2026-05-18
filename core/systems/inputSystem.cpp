#include "inputSystem.h"
#include <iostream>
#include <memory>
#include "../components/cInput.h"
#include "../constants/gameConstants.h"

InputSystem::InputSystem()
{
}

void InputSystem::handleAction(const Action& action, std::shared_ptr<Entity> actor)
{
	CInput& input = actor->getComponent<CInput>();

	bool isPressed = action.type() == actionConstants::START_ACT;

	if (action.name() == actionConstants::MOVE_LEFT_ACT)
	{
		input.left = isPressed;
	}
	if (action.name() == actionConstants::MOVE_RIGHT_ACT)
	{
		input.right = isPressed;
	}
	if (action.name() == actionConstants::MOVE_UP_ACT)
	{
		input.up = isPressed;
	}
	if (action.name() == actionConstants::MOVE_DOWN_ACT)
	{
		input.down = isPressed;
	}
	if (action.name() == actionConstants::SELECT_ACT)
	{
		input.selectedPressed = isPressed;
	}
	if (action.name() == actionConstants::INTERACTION_ACT)
	{
		input.interactPressed = isPressed;
	}
	if (action.name() == actionConstants::SCROLL_WHEEL_UP_ACT)
	{
		input.hotbarNextPressed = isPressed;
	}
	if (action.name() == actionConstants::SCROLL_WHEEL_DOWN_ACT) 
	{
		input.hotbarLastPressed = isPressed;
	}
}
