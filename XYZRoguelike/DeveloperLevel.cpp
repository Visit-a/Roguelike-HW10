#include "DeveloperLevel.h"

using namespace XYZEngine;

namespace XYZRoguelike
{
	void DeveloperLevel::Start()
	{
		const int width = 8;
		const int height = 6;

		for (int y = 0; y <= height; ++y)
		{
			for (int x = 0; x <= width; ++x)
			{
				if (x != 0 && x != width && y != 0 && y != height)
				{
					continue;
				}

				int textureIndex = 38;
				if (x == 0 && y == 0)
				{
					textureIndex = 25;
				}
				else if (x == width && y == 0)
				{
					textureIndex = 27;
				}
				else if (x == 0 && y == height)
				{
					textureIndex = 1;
				}
				else if (x == width && y == height)
				{
					textureIndex = 3;
				}
				else if (x == 0 || x == width)
				{
					textureIndex = 12;
				}

				Vector2Df position{ x * 128.f, y * 128.f };
				walls.push_back(std::make_unique<Wall>(position, textureIndex));
			}
		}

		player = std::make_unique<Player>(Vector2Df{ 384.f, 384.f });
		enemy = std::make_unique<Enemy>(Vector2Df{ 704.f, 384.f });
		music = std::make_unique<Music>("music");
	}

	void DeveloperLevel::Restart()
	{
		Stop();
		Start();
	}

	void DeveloperLevel::Stop()
	{
		music.reset();
		walls.clear();
		enemy.reset();
		player.reset();
		GameWorld::Instance()->Clear();
	}
}
