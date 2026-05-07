#include "cInput.h"

CInput::CInput()
{
	this->up = false;
	this->down = false;
	this->left = false;
	this->right = false;
	this->canJump = true;
	this->attack = false;
	this->isRunning = false;
	this->defending = false;
}
