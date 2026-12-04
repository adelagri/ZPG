/*
* Adéla Grichová
* GRI0073
* ZPG 2026
*/

#include "ClassroomScene.h"

#include "skybox.h"
#include "classroom/room.h"
#include "classroom/chair.h"
#include "classroom/table.h"
#include "classroom/whiteboard.h"
#include "classroom/doorWithFrame.h"
#include "login.h"

namespace
{
	// Helper function to create a composite transformation
	std::shared_ptr<TransformationComposite> MakeTransform(const glm::vec3& position, float yawDeg = 0.0f, float scale = 1.0f)
	{
		auto t = std::make_shared<TransformationComposite>();
		t->Add(std::make_shared<Translation>(position));
		if (yawDeg != 0.0f) {
			t->Add(std::make_shared<Rotation>(yawDeg, glm::vec3(0.0f, 1.0f, 0.0f)));
		}
		if (scale != 1.0f) {
			t->Add(std::make_shared<Scale>(glm::vec3(scale)));
		}
		return t;
	}
}

ClassroomScene::ClassroomScene(Camera& camera) : Scene(camera)
{
	// Add shader programs
	ShaderProgram* skyShader = AddShaderProgram("shaders/classroom/skybox.vert", "shaders/classroom/skybox_tex.frag");
	ShaderProgram* roomShader = AddShaderProgram("shaders/classroom/tex.vert", "shaders/classroom/tex.frag");
	ShaderProgram* loginShader = AddShaderProgram("shaders/login.vert", "shaders/login_blinn.frag");

	//AddLight(Light::Directional(glm::vec3(8.0f, 5.0f, 2.0f), glm::vec3(1.0f, 1.0f, 0.5f)));
	//AddLight(Light::Point(glm::vec3(0.0f, 1.8f, 0.0f), 3.0f, 0.5f, 0.08f, glm::vec3(1.0f)), nullptr, true);
	AddLight(Light::Spot(glm::vec3(0.0f), glm::vec3(0, 0, -1), 3.0f, 0.09f, 0.032f, 10.0f, 25.0f), nullptr,
		true)->SetOn(false);

	// Connect the lights to the shaders
	ConnectLights(roomShader);
	ConnectLights(loginShader);

	// Add models
	Model* skyModel = AddModel(skybox, LAYOUT_POS_NORMAL_TEXCOORD);
	Model* roomModel = AddModel(room, LAYOUT_POS_NORMAL_TEXCOORD);
	Model* chairModel = AddModel(chair, LAYOUT_POS_NORMAL_TEXCOORD);
	Model* tableModel = AddModel(table, LAYOUT_POS_NORMAL_TEXCOORD);
	Model* whiteboardModel = AddModel(whiteboard, LAYOUT_POS_NORMAL_TEXCOORD);
	Model* doorModel = AddModel(doorWithFrame, LAYOUT_POS_NORMAL_TEXCOORD);
	Model* loginModel = AddModel(login, LAYOUT_POS_NORMAL);

	// Set up the skybox
	SetSkybox(skyModel, skyShader, {
		"textures/cubemap/posx.jpg",   // +X
		"textures/cubemap/negx.jpg",    // -X
		"textures/cubemap/posy.jpg",     // +Y
		"textures/cubemap/negy.jpg",  // -Y
		"textures/cubemap/posz.jpg",   // +Z
		"textures/cubemap/negz.jpg"     // -Z
	});

	// Load textures
	Texture* roomTexture = AddTexture("textures/EB408.png");
	Texture* doorTexture = AddTexture("textures/door.png");
	Texture* tableTexture = AddTexture("textures/table.png");
	Texture* chairTexture = AddTexture("textures/chair.png");
	Texture* whiteboardTexture = AddTexture("textures/phong.png");

	// Set up the room
	DrawableObject* roomObject = AddObject(roomModel, roomShader, MakeTransform(glm::vec3(0.0f, -1.0f, 0.0f)), false, roomTexture);
	roomObject->SetMaterial({ 1.0f, 1.0f, 0.3f, 32.0f });
	AddObject(doorModel, roomShader, MakeTransform(glm::vec3(-2.43f, -1.0f, 7.81f)), true, doorTexture);
	AddObject(whiteboardModel, roomShader, MakeTransform(glm::vec3(-3.8f, -1.0f, 3.5f)), true, whiteboardTexture);
	AddObject(loginModel, loginShader, MakeTransform(glm::vec3(-3.6f, -0.5f, 6.0f), 90.0f, 0.5f), true);

	// Set up the tables and chairs
	// Two rows, each with three desks and chairs
	const float rowX[] = { 0.0f, 2.0f };     // x position of each row
	const int desksPerRow = 3;
	const float firstDeskZ = 1.5f;           // z of the first desk in a row
	const float deskSpacing = 1.8f;
	const glm::vec3 chairOffset(0.5f, 0.0f, 0.0f);

	for (float x : rowX) {
		for (int i = 0; i < desksPerRow; i++) {
			glm::vec3 deskPos(x, -1.0f, firstDeskZ + i * deskSpacing);
			AddObject(tableModel, roomShader, MakeTransform(deskPos, -90.0f), true, tableTexture);
			AddObject(chairModel, roomShader, MakeTransform(deskPos + chairOffset, -90.0f), true, chairTexture);
		}
	}

	// Add placeable objects for the user to place in the scene
	AddPlaceable({ roomShader, chairModel, chairTexture });
	AddPlaceable({ roomShader, tableModel, tableTexture });
}

void ClassroomScene::OnUpdate(float deltaTime)
{
}
