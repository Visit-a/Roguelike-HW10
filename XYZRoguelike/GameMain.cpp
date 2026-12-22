// ©2023, XYZ School. All rights reserved.
// Authored by Aleksandr Rybalka (polterageist@gmail.com)

#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Engine.h"
#include "ResourceSystem.h"
#include "DeveloperLevel.h"
#include "Matrix2D.h"
#include <filesystem>
#include <stdexcept>
#include <windows.h>

using namespace XYZRoguelike;

int main()
{
	wchar_t path[32768]{};
	const DWORD length = GetModuleFileNameW(nullptr, path, static_cast<DWORD>(std::size(path)));
	if (length == 0 || length >= std::size(path))
	{
		throw std::runtime_error("Could not locate the game executable");
	}
	std::filesystem::current_path(std::filesystem::path(path).parent_path());

	XYZEngine::RenderSystem::Instance()->SetMainWindow(new sf::RenderWindow(sf::VideoMode(1280, 720), "XYZRoguelike"));

	auto resources = XYZEngine::ResourceSystem::Instance();
	resources->LoadTexture("ball", "Resources/Textures/ball.png");
	resources->LoadTexture("enemy", "Resources/Textures/HW10Enemy.png");
	resources->LoadTextureMap("level_walls", "Resources/TextureMaps/Wall.png", { 16, 16 }, 48, false);
	resources->LoadSound("music", "Resources/Sounds/DungeonLoop.wav");

	auto developerLevel = std::make_shared<DeveloperLevel>();
	developerLevel->Start();

	XYZEngine::RenderSystem::Instance()->GetMainWindow().setVerticalSyncEnabled(true);
	XYZEngine::Engine::Instance()->Run();

	developerLevel->Stop();
	resources->Clear();

	return 0;
}
