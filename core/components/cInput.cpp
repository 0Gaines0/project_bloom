#include "cInput.h"

CInput::CInput()
{
	this->up = false;
	this->down = false;
	this->left = false;
	this->right = false;
	this->running = false;
	this->selectedPressed = false;
	this->interactPressed = false;
	this->hotbarNextPressed = false;
	this->hotbarLastPressed = false;
	this->hotbarDirectSystem = -1;
}
