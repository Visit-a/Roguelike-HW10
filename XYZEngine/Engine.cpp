#include "pch.h"
#include "Engine.h"
#include <iostream>
#include "GameWorld.h"
#include "RenderSystem.h"

namespace XYZEngine
{
	Engine* Engine::Instance()
	{
		static Engine instance;
		return &instance;
	}

	Engine::Engine()
	{
		unsigned int seed = (unsigned int)time(nullptr);
		srand(seed);
	}

	void Engine::Run()
	{
		sf::Clock gameClock;
		sf::Event event;
		const float tick = PhysicsSystem::Instance()->GetFixedDeltaTime();
		float accumulator = 0;
		
		while (RenderSystem::Instance()->GetMainWindow().isOpen())
		{
			sf::Time dt = gameClock.restart();
			float deltaTime = dt.asSeconds();

			while (RenderSystem::Instance()->GetMainWindow().pollEvent(event))
			{
				if (event.type == sf::Event::Closed)
				{
					RenderSystem::Instance()->GetMainWindow().close();
				}
			}

			if (!RenderSystem::Instance()->GetMainWindow().isOpen())
			{
				break;
			}

			RenderSystem::Instance()->GetMainWindow().clear();

			accumulator += std::min(deltaTime, 0.1f);
			while (accumulator >= tick) {
				GameWorld::Instance()->Update(tick);
				PhysicsSystem::Instance()->Update();
				GameWorld::Instance()->LateUpdate();
				accumulator -= tick;
			}
			GameWorld::Instance()->Render();

			RenderSystem::Instance()->GetMainWindow().display();
		}
	}
}