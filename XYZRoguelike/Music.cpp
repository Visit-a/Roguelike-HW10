#include "Music.h"
#include <AudioComponent.h>
#include <ResourceSystem.h>

namespace XYZRoguelike
{
	Music::Music(const std::string& soundName)
	{
		gameObject = XYZEngine::GameWorld::Instance()->CreateGameObject("Music: " + soundName);
		auto music = gameObject->AddComponent<XYZEngine::AudioComponent>();
		music->SetAudio(*XYZEngine::ResourceSystem::Instance()->GetSound(soundName));
		music->SetLoop(true);
		music->SetVolume(22.f);
		music->Play();
	}
}
