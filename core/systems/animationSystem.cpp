#include "animationSystem.h"
#include "../components/components.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <iostream>
#include <memory>
#include <ostream>
#include "../constants/gameConstants.h"

AnimationSystem::AnimationSystem()
{
}

AnimationSystem::~AnimationSystem()
{
}

void AnimationSystem::update(EntityManager& entityManager, Assets& assets, float deltaTime)
{
	for (auto e : entityManager.getEntitiesOfType<CAnimation>())
	{
		CAnimation& eAnimation = e->getComponent<CAnimation>();
		CState& cState = e->getComponent<CState>();
		CTransform& cTransform = e->getComponent<CTransform>();

		if (eAnimation.animation.name() != cState.state)
		{
			eAnimation.setAnimation(*assets.getAnimation(cState.state));
		}

		eAnimation.transform(cTransform);
		eAnimation.animation.update(deltaTime);

		if (
			eAnimation.animation.mode() == AnimationMode::ONESHOT &&
			eAnimation.animation.finished()
		)
		{
			e->deactivate();
		}
	}
}

void AnimationSystem::draw(sf::RenderWindow& win, EntityManager& entityManager)
{
	std::shared_ptr<Entity> tempPlayer;
	for (auto& e : entityManager.getEntitiesOfType<CAnimation>())
	{
		if (e->type() == entityTypeConstants::PLAYER_ENTITY_TYPE)
		{
			tempPlayer = e;
			continue;
		}
		win.draw(e->getComponent<CAnimation>().animation.sprite());
	}

	if (tempPlayer)
	{
		win.draw(tempPlayer->getComponent<CAnimation>().animation.sprite());
	}
}
