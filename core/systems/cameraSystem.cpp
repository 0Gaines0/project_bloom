#include "cameraSystem.h"
#include "../constants/windowConstants.h"
#include <memory>
#include "../components/cTransform.h"

CameraSystem::CameraSystem()
{
}

void CameraSystem::init(sf::View& cameraSystem)
{
	cameraSystem.setSize(WINDOW_WIDTH, WINDOW_HEIGHT);
	cameraSystem.setCenter(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f);
}


void CameraSystem::update(sf::View& cameraSystem, std::shared_ptr<Entity> actor)
{
	Vector2 actorPos = actor->getComponent<CTransform>().position;
	cameraSystem.setCenter(actorPos.x, actorPos.y);
}
