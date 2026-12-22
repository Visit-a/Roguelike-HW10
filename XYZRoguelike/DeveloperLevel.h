#pragma once

#include "Scene.h"
#include "Player.h"
#include "Enemy.h"
#include "Wall.h"
#include "Music.h"
#include <memory>
#include <vector>

namespace XYZRoguelike
{
	class DeveloperLevel : public XYZEngine::Scene
	{
	public:
		void Start() override;
		void Restart() override;
		void Stop() override;

	private:
		std::unique_ptr<Player> player;
		std::unique_ptr<Enemy> enemy;
		std::vector<std::unique_ptr<Wall>> walls;
		std::unique_ptr<Music> music;
	};
}
