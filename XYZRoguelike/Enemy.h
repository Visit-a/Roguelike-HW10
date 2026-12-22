#pragma once

#include <GameWorld.h>

namespace XYZRoguelike
{
	class Enemy
	{
	public:
		Enemy(const XYZEngine::Vector2Df& position);
	private:
		XYZEngine::GameObject* gameObject;
	};
}
