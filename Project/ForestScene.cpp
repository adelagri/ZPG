/*
* Adéla Grichová
* GRI0073
* ZPG 2026
*/

#include "ForestScene.h"

#include "forest/tree.h"
#include "forest/bushes.h"
#include "forest/plain.h"
#include "clock.h"
#include "sphere.h"
#include "login.h"
#include "ClockHands.h"

namespace
{
	static float RandomFloat(float min, float max)
	{
		float random = ((float)rand()) / (float)RAND_MAX; // random float between 0.0 and 1.0
		float range = max - min;
		return (random * range) + min;
	}
}

ForestScene::ForestScene(Camera& camera) : Scene(camera)
{
	// Add shader programs
	ShaderProgram* treeShader = AddShaderProgram("shaders/forest/tree.vert", "shaders/forest/forest-blinn.frag");
	ShaderProgram* bushShader = AddShaderProgram("shaders/forest/bush.vert", "shaders/forest/forest-blinn.frag");
	clockShader = AddShaderProgram("shaders/forest/clock.vert", "shaders/forest/forest-blinn.frag");
	ShaderProgram* plainShader = AddShaderProgram("shaders/forest/plain.vert", "shaders/forest/plain_tex.frag");
	ShaderProgram* fireflyShader = AddShaderProgram("shaders/forest/firefly.vert", "shaders/forest/firefly-const.frag");
	ShaderProgram* loginShader = AddShaderProgram("shaders/login.vert", "shaders/forest/forest-blinn.frag");

	// Add models
	Model* treeModel = AddModel(tree, LAYOUT_POS_NORMAL);
	Model* bushModel = AddModel(bushes, LAYOUT_POS_NORMAL);
	Model* clockModel = AddModel(clockMod, LAYOUT_POS_NORMAL_COLOR);
	Model* plainModel = AddModel(plain, LAYOUT_POS_NORMAL_TEXCOORD);
	Model* fireflyModel = AddModel(sphere, LAYOUT_POS_NORMAL);
	Model* loginModel = AddModel(login, LAYOUT_POS_NORMAL);

	// Add fireflies
	for (int i = 0; i < 8; i++) {
		float x = RandomFloat(-5.0f, 5.0f);
		float y = RandomFloat(0.0f, 1.0f);
		float z = RandomFloat(-5.0f, 5.0f);
		auto fireflyTransform = std::make_shared<TransformationComposite>();
		fireflyTransform->Add(std::make_shared<DynamicRotation>(RandomFloat(10.0f, 20.0f), glm::vec3(0, 1, 0)));
		fireflyTransform->Add(std::make_shared<Translation>(glm::vec3(x, 4, z)));

		fireflyTransform->Add(std::make_shared<DynamicRotation>(RandomFloat(10.0f, 20.0f), glm::vec3(1, 0, 0)));
		fireflyTransform->Add(std::make_shared<Translation>(glm::vec3(x, y, z)));
		fireflyTransform->Add(std::make_shared<Scale>(glm::vec3(0.02f)));

		AddObject(fireflyModel, fireflyShader, fireflyTransform, false);

		AddLight(Light::Point(glm::vec3(0.0f, 0.1f, 0.0f), 4.0f, 0.8f, 1.5f, glm::vec3(1.0f, 1.0f, 0.73f)), fireflyTransform);
	}
	
	AddLight(Light::Spot(glm::vec3(0.0f), glm::vec3(0, 0, -1), 3.0f, 0.09f, 0.032f, 10.0f, 25.0f),
		nullptr, true)->SetOn(false);

	// Connect the lights to the shaders
	ConnectLights(treeShader);
	ConnectLights(bushShader);
	ConnectLights(clockShader);
	ConnectLights(plainShader);
	ConnectLights(loginShader);

	// Load textures
	Texture* plainTexture = AddTexture("textures/grass.png");

	// Add trees and bushes at random positions
	for (int i = 0; i < 74; i++) {
		float x = RandomFloat(-30.0f, 30.0f);
		float z = RandomFloat(-0.8f, 20.0f);

		float angle = RandomFloat(0.0f, 359.0f);	// random rotation angle in degrees
		float scale = RandomFloat(0.5f, 1.2f);

		auto treeTransform = std::make_shared<TransformationComposite>();
		treeTransform->Add(std::make_shared<Translation>(glm::vec3(x, -1.0f, z)));
		treeTransform->Add(std::make_shared<Rotation>(angle, glm::vec3(0, 1, 0)));
		treeTransform->Add(std::make_shared<Scale>(glm::vec3(scale)));

		AddObject(treeModel, treeShader, treeTransform, false);
	}

	for (int i = 0; i < 150; i++) {
		float x = RandomFloat(-30.0f, 30.0f);
		float z = RandomFloat(-0.8f, 20.0f);

		float angle = RandomFloat(0.0f, 359.0f);	// random rotation angle in degrees
		float scale = RandomFloat(0.8f, 2.0f);

		auto bushTransform = std::make_shared<TransformationComposite>();
		bushTransform->Add(std::make_shared<Translation>(glm::vec3(x, -1.0f, z)));
		bushTransform->Add(std::make_shared<Rotation>(angle, glm::vec3(0, 1, 0)));
		bushTransform->Add(std::make_shared<Scale>(glm::vec3(scale)));

		AddObject(bushModel, bushShader, bushTransform, false);
	}

	auto clockTransform = std::make_shared<TransformationComposite>();
	clockTransform->Add(std::make_shared<Translation>(glm::vec3(1.0f, 0.3f, 4.5f)));
	clockTransform->Add(std::make_shared<Rotation>(-180.0f, glm::vec3(0, 1, 0)));
	clockTransform->Add(std::make_shared<Scale>(glm::vec3(-0.5f, 0.5f, 0.5f)));
	AddObject(clockModel, clockShader, clockTransform, false);

	auto plainTransform = std::make_shared<TransformationComposite>();
	plainTransform->Add(std::make_shared<Translation>(glm::vec3(0.0f, -1.0f, 0.0f)));
	plainTransform->Add(std::make_shared<Scale>(glm::vec3(60.0f, 1.0f, 60.0f)));
	DrawableObject* plainObject = AddObject(plainModel, plainShader, plainTransform, false, plainTexture);
	plainObject->SetMaterial({ 1.0f, 1.0f, 0.2f, 32.0f });	// Set the material properties for the plain

	auto loginTransform = std::make_shared<TransformationComposite>();
	loginTransform->Add(std::make_shared<Translation>(glm::vec3(0.0f, 0.0f, 5.0f)));
	loginTransform->Add(std::make_shared<Scale>(glm::vec3(0.5f)));
	AddObject(loginModel, loginShader, loginTransform, false);
}

void ForestScene::OnUpdate(float deltaTime)
{
	ClockHands::Update(clockShader);	// Update the clock hands based on the current time
}

glm::vec3 ForestScene::ClearColor() const
{
	return glm::vec3(0.0f, 0.0f, 0.10f);
}
