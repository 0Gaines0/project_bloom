#include "cTowerWeapon.h"


CTowerWeapon::CTowerWeapon(size_t towerId)
{
	this->firing = false;
	this->parentTowerId = towerId;
	this->firingElapsedTime = 0.f;
	this->firingDuration = 0.48f;
}
