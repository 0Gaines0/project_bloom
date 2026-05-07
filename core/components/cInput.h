#pragma once
#include "iComponent.h"


class CInput : public IComponent
{
	public:
		bool up;
		bool down;
		bool left;
		bool right;
		bool canJump;
		bool attack;
		bool isRunning;
		bool defending;


		CInput();

};
