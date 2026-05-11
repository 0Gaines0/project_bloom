#include "animationSystem.h"
#include "../components/components.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <iostream>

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
	}	
}

void AnimationSystem::draw(sf::RenderWindow& win, EntityManager& entityManager)
{
	for (auto& e : entityManager.getEntitiesOfType<CAnimation>())
	{
		win.draw(e->getComponent<CAnimation>().animation.sprite());
	}
}
