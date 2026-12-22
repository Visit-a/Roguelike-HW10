#include "Enemy.h"
#include "FindPlayerComponent.h"
#include <ResourceSystem.h>
#include <SpriteColliderComponent.h>

namespace XYZRoguelike
{
	Enemy::Enemy(const XYZEngine::Vector2Df& position)
	{
		gameObject = XYZEngine::GameWorld::Instance()->CreateGameObject("Enemy");
		auto transform = gameObject->GetComponent<XYZEngine::TransformComponent>();
		transform->SetWorldPosition(position);

		auto renderer = gameObject->AddComponent<XYZEngine::SpriteRendererComponent>();
		renderer->SetTexture(*XYZEngine::ResourceSystem::Instance()->GetTextureShared("enemy"));
		renderer->SetPixelSize(48, 48);

		auto search = gameObject->AddComponent<FindPlayerComponent>();
		search->SetRadius(260.f);
		search->SetSpeed(100.f);

		auto rigidbody = gameObject->AddComponent<XYZEngine::RigidbodyComponent>();
		rigidbody->SetKinematic(false);

		auto collider = gameObject->AddComponent<XYZEngine::SpriteColliderComponent>();
	}
}
