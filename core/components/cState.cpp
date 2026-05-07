#include "cState.h"
#include <algorithm>
#include <cctype>

CState::CState()
{
	this->state = "IDLE";
}

CState::CState(std::string& state)
{
	std::transform(state.begin(), state.end(), state.begin(), ::toupper);
	this->state = state;
}
