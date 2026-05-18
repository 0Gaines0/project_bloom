#pragma once
#include "iComponent.h"


class CInput : public IComponent
{
	public:
		bool up;
		bool down;
		bool left;
		bool right;
		bool running;
		bool selectedPressed;
		bool interactPressed;

		bool hotbarNextPressed;
		bool hotbarLastPressed;
		int hotbarDirectSystem;


		CInput();

};
