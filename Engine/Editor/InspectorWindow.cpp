#include "InspectorWindow.h"
#include "ImGuiManager.h"
#include "../Core/Engine.h"
#include "../Object/GameObject.h"
#include "../Component/SpriteComponent.h"
#include "../Component/CameraComponent.h"
#include "../Component/ColliderBox2D.h"
#include "../Component/ColliderCircle.h"
#include "imgui/imgui.h"
#include <typeinfo>

void InspectorWindow::Draw()
{
	if (!ImGui::Begin(_name.c_str(), &_isOpen))
	{
		ImGui::End();
		return;
	}
	GameObject* selected = _manager->GetSelected();
	if (!selected)
	{
		ImGui::TextDisabled("No Object Selected");
		ImGui::End();
		return;
	}
	char name[64];
	strncpy_s(name, selected->GetName().c_str(), _TRUNCATE);
	if(ImGui::InputText("Name", name, sizeof(name)) && name[0])
		selected->SetName(name);
	ImGui::Separator();
	Transform* transform = selected->GetTransform();
	if (transform && ImGui::CollapsingHeader("Transform", ImGuiTreeNodeFlags_DefaultOpen))
		DrawTransform(transform);
	// Component Inspector
	for (const std::unique_ptr<Component>& component : selected->GetComponents())
	{
		ImGui::PushID(component.get());
		if (SpriteComponent* sprite = dynamic_cast<SpriteComponent*>(component.get()))
			DrawSprite(sprite);
		else if (CameraComponent* camera = dynamic_cast<CameraComponent*>(component.get()))
			DrawCamera(camera);
		else if (ColliderComponent* collider = dynamic_cast<ColliderComponent*>(component.get()))
			DrawCollider(collider);
		else if (component.get() != selected->GetRoot())
			ImGui::TextDisabled("%s", typeid(*component).name());
		ImGui::PopID();
	}
	DrawAddComponent(selected);
	ImGui::End();
}

void InspectorWindow::SetSpriteShader(SpriteComponent *sprite, bool isTexture)
{
	ResourceManager* resourceManager = _engine->GetResourceManager();
	sprite->SetMesh(resourceManager->GetMesh(isTexture ? "SpriteQuad" : "Quad"));
	sprite->SetShader(resourceManager->GetShader(isTexture? "SpriteShader" : "ColorShader"));
}

bool InspectorWindow::DrawHeader(const char* label, Component* component)
{
	bool isOpen = ImGui::CollapsingHeader(label, ImGuiTreeNodeFlags_DefaultOpen);
	if(component != _manager->GetSelected()->GetRoot() && ImGui::BeginPopupContextItem())
	{
		if(ImGui::MenuItem("Remove Component"))
			component->Destroy();
		ImGui::EndPopup();
	}
	return isOpen;
}

void InspectorWindow::DrawAddComponent(GameObject* object)
{
	ImGui::Separator();
	if(ImGui::Button("Add Component", ImVec2(-1.0f, 0.0f)))
		ImGui::OpenPopup("AddComponent");
	if(!ImGui::BeginPopup("AddComponent"))
		return;

	SceneComponent* root      = object->GetRoot();
	SceneComponent* component = nullptr;
	if(ImGui::MenuItem("Sprite"))
	{
		SpriteComponent* sprite = object->CreateComponent<SpriteComponent>();
		sprite->SetSize(100.0f, 100.0f);
		SetSpriteShader(sprite, false);
		component = sprite;
	}
	if(ImGui::MenuItem("Box Collider"))
	{
		ColliderBox2D* box = object->CreateComponent<ColliderBox2D>();
		box->SetSize(100.0f, 100.0f);
		component = box;
	}
	if(ImGui::MenuItem("Circle Collider"))
	{
		ColliderCircle* circle = object->CreateComponent<ColliderCircle>();
		circle->SetRadius(50.0f);
		component = circle;
	}
	if(ImGui::MenuItem("Camera"))
	{
		CameraComponent* camera = object->CreateComponent<CameraComponent>();
		camera->Initialize(_engine->GetWidth(), _engine->GetHeight());
		component = camera;
	}
	if(component)
		component->SetParent(root);
	ImGui::EndPopup();
}

void InspectorWindow::DrawTexture(SpriteComponent* sprite)
{
	const auto& textures = _engine->GetResourceManager()->GetTextures();
	std::string current  = "None";
	for(const auto& [name, texture] : textures)
		if(texture == sprite->GetTexture())
			current = name;
	
	if(!ImGui::BeginCombo("Texture", current.c_str()))
		return;
	
	if(ImGui::Selectable("None", current == "None"))
	{
		sprite->RemoveAnimation();
		sprite->SetTexture(nullptr);
		SetSpriteShader(sprite, false);
	}
	for(const auto& [name, texture] : textures)
	{
		if(ImGui::Selectable(name.c_str(), current == name))
		{
			sprite->RemoveAnimation();
			sprite->SetTexture(texture);
			SetSpriteShader(sprite, true);
		}
	}
	ImGui::EndCombo();
}

void InspectorWindow::DrawAnimation(SpriteComponent* sprite)
{
	const auto& sequences = _engine->GetResourceManager()->GetAnimSequences2D();
	std::string current  = "None";
	AnimationSequence2DData* animation = sprite->GetAnimation() ? sprite->GetAnimation()->GetCurrentAnimation() : nullptr;
	for(const auto& [name, sequence] : sequences)
		if(animation && animation->GetSequence() == sequence)
			current = name;
	
	if(!ImGui::BeginCombo("Animation", current.c_str()))
		return;
	
	if(ImGui::Selectable("None", current == "None"))
	{
		sprite->RemoveAnimation();
		sprite->SetTexture(sprite->GetTexture());
	}

	for(const auto& [name, sequence] : sequences)
	{
		if(ImGui::Selectable(name.c_str(), current == name))
		{
			sprite->CreateAnimation()->AddAnimation(sequence, name);
			SetSpriteShader(sprite, true);
		}
	}
	ImGui::EndCombo();
}

void InspectorWindow::DrawLayer(SpriteComponent* sprite)
{
	if(!ImGui::BeginCombo("Layer", sprite->GetLayerName().c_str()))
		return;
	
	for(const RenderLayer& layer : _engine->GetRenderManager()->GetLayers())
		if(ImGui::Selectable(layer.Name.c_str(), layer.Name == sprite->GetLayerName()))
			sprite->SetLayerName(layer.Name);

	ImGui::EndCombo();
}

void InspectorWindow::DrawTransform(Transform *transform)
{
	Vector3 position = transform->GetPosition();
	if (ImGui::DragFloat3("Position", &position.x))
		transform->SetPosition(position.x, position.y, position.z);
	Vector3 rotation = transform->GetRotation();
	if (ImGui::DragFloat3("Rotation", &rotation.x))
		transform->SetRotation(rotation.x, rotation.y, rotation.z);
	Vector3 scale = transform->GetScale();
	if (ImGui::DragFloat3("Scale", &scale.x, 0.01f))
		transform->SetScale(scale.x, scale.y, scale.z);
}

void InspectorWindow::DrawLocalTransform(SceneComponent* component)
{
	if (component == _manager->GetSelected()->GetRoot())
		return;
	ImGui::TextDisabled("Local Transform (relative to parent)");
	DrawTransform(component->GetTransform());
	ImGui::Separator();
}

void InspectorWindow::DrawSprite(SpriteComponent* sprite)
{
	if(!DrawHeader("Sprite", sprite))
		return;
	DrawLocalTransform(sprite);
	DrawTexture(sprite);
	DrawAnimation(sprite);
	DrawLayer(sprite);
	Vector2 size = sprite->GetSize();
	if (sprite->GetAnimation())
		ImGui::Text("Size %.0f x %.0f (animation frame)", size.x, size.y);
	else
		if (ImGui::DragFloat2("Size", &size.x))
			sprite->SetSize(size.x, size.y);
	const Vector2& startUV = sprite->GetStartUV();
	const Vector2& endUV   = sprite->GetEndUV();
	ImGui::Text("UV (%.2f, %.2f) ~ (%.2f, %.2f)", startUV.x, startUV.y, endUV.x, endUV.y);
}

void InspectorWindow::DrawCamera(CameraComponent* camera)
{
	if(!DrawHeader("Camera", camera))
		return;
	DrawLocalTransform(camera);
	float zoom = camera->GetZoom();
	if (ImGui::DragFloat("Zoom", &zoom, 0.01f, 0.1f, 10.0f))
		camera->SetZoom(zoom);
	CameraManager* cameraManager = _engine->GetSceneManager()->GetScene()->GetCameraManager();
	if(cameraManager->GetCurrentCamera() == camera)
		ImGui::Text("Current Camera");
	else if(ImGui::Button("Set Current Camera"))
		cameraManager->SetCurrentCamera(camera);
}

void InspectorWindow::DrawCollider(ColliderComponent* collider)
{
	if (!DrawHeader("Collider", collider))
		return;
	DrawLocalTransform(collider);
	// Size Of Shape
	if (ColliderBox2D* box = dynamic_cast<ColliderBox2D*>(collider))
	{
		Vector2 size = box->GetSize();
		if (ImGui::DragFloat2("Size", &size.x))
			box->SetSize(size.x, size.y);
	}
	else if (ColliderCircle* circle = dynamic_cast<ColliderCircle*>(collider))
	{
		float radius = circle->GetRadius();
		if (ImGui::DragFloat("Radius", &radius, 0.5f))
			circle->SetRadius(radius);
	}
	// Profile Select (None = 모두 충돌)
	CollisionManager* collisionManager = _engine->GetCollisionManager();
	const CollisionProfile* profile = collider->GetProfile();
	if (ImGui::BeginCombo("Profile", profile ? profile->Name.c_str() : "None"))
	{
		if (ImGui::Selectable("None", !profile))
			collider->SetProfile(nullptr);
		for (const auto& [name, item] : collisionManager->GetProfiles())
			if (ImGui::Selectable(name.c_str(), profile == &item))
				collider->SetProfile(collisionManager->FindProfile(name));
		ImGui::EndCombo();
	}
	ImGui::Text("Colliding %s", collider->IsColliding() ? "Yes" : "No");
}
