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

ClassroomScene::ClassroomScene(Camera& camera) : Scene(camera), light(glm::vec3(0.0f, 1.2f, 3.8f), 1.0f, 0.09f, 0.032f)
{
	ShaderProgram* skyShader = AddShaderProgram("shaders/texture/skybox.vert", "shaders/texture/skybox_tex.frag");
	ShaderProgram* roomShader = AddShaderProgram("shaders/texture/room.vert", "shaders/texture/room_tex.frag");
	ShaderProgram* chairShader = AddShaderProgram("shaders/texture/chair.vert", "shaders/texture/chair_tex.frag");
	ShaderProgram* tableShader = AddShaderProgram("shaders/texture/table.vert", "shaders/texture/table_tex.frag");
	ShaderProgram* whiteboardShader = AddShaderProgram("shaders/texture/whiteboard.vert", "shaders/texture/whiteboard_tex.frag");
	ShaderProgram* doorShader = AddShaderProgram("shaders/texture/door.vert", "shaders/texture/door_tex.frag");
	ShaderProgram* loginShader = AddShaderProgram("shaders/login.vert", "shaders/default.frag");

	light.Attach(roomShader);
	light.Attach(doorShader);
	light.Attach(tableShader);
	light.Attach(chairShader);
	light.Attach(whiteboardShader);

	Model* skyModel = AddModel(skybox, LAYOUT_POS_NORMAL_TEXCOORD);
	Model* roomModel = AddModel(room, LAYOUT_POS_NORMAL_TEXCOORD);
	Model* chairModel = AddModel(chair, LAYOUT_POS_NORMAL_TEXCOORD);
	Model* tableModel = AddModel(table, LAYOUT_POS_NORMAL_TEXCOORD);
	Model* whiteboardModel = AddModel(whiteboard, LAYOUT_POS_NORMAL_TEXCOORD);
	Model* doorModel = AddModel(doorWithFrame, LAYOUT_POS_NORMAL_TEXCOORD);
	Model* loginModel = AddModel(login, LAYOUT_POS_NORMAL);

	SetSkybox(skyModel, skyShader, {
		"textures/cubemap/posx.jpg",   // +X
		"textures/cubemap/negx.jpg",    // -X
		"textures/cubemap/posy.jpg",     // +Y
		"textures/cubemap/negy.jpg",  // -Y
		"textures/cubemap/posz.jpg",   // +Z
		"textures/cubemap/negz.jpg"     // -Z
		});

	// Set up the room
	auto roomTransform = std::make_shared<TransformationComposite>();
	roomTransform->Add(std::make_shared<Translation>(glm::vec3(0.0f, -1.0f, 0.0f)));

	Texture* roomTexture = AddTexture("textures/EB408.png");
	roomShader->Use();
	roomShader->SetUniform("textureUnitID", 0);

	DrawableObject* roomObject = AddObject(roomModel, roomShader, roomTransform, false);
	roomObject->SetTexture(roomTexture);

	// Set up the door
	auto doorTransform = std::make_shared<TransformationComposite>();
	doorTransform->Add(std::make_shared<Translation>(glm::vec3(-2.43f, -1.0f, 7.81f)));
	DrawableObject* doorObject = AddObject(doorModel, doorShader, doorTransform, true);

	Texture* doorTexture = AddTexture("textures/door.png");
	doorShader->Use();
	doorShader->SetUniform("textureUnitID", 0);

	doorObject->SetTexture(doorTexture);
	
	// Set up the tables
	auto tableTransform1 = std::make_shared<TransformationComposite>();
	tableTransform1->Add(std::make_shared<Translation>(glm::vec3(2.0f, -1.0f, 1.5f)));
	tableTransform1->Add(std::make_shared<Rotation>(-90.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	DrawableObject* tableObject1 = AddObject(tableModel, tableShader, tableTransform1, true);

	auto tableTransform2 = std::make_shared<TransformationComposite>();
	tableTransform2->Add(std::make_shared<Translation>(glm::vec3(2.0f, -1.0f, 3.3f)));
	tableTransform2->Add(std::make_shared<Rotation>(-90.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	DrawableObject* tableObject2 = AddObject(tableModel, tableShader, tableTransform2, true);

	auto tableTransform3 = std::make_shared<TransformationComposite>();
	tableTransform3->Add(std::make_shared<Translation>(glm::vec3(2.0f, -1.0f, 5.1f)));
	tableTransform3->Add(std::make_shared<Rotation>(-90.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	DrawableObject* tableObject3 = AddObject(tableModel, tableShader, tableTransform3, true);

	auto tableTransform4 = std::make_shared<TransformationComposite>();
	tableTransform4->Add(std::make_shared<Translation>(glm::vec3(0.0f, -1.0f, 1.5f)));
	tableTransform4->Add(std::make_shared<Rotation>(-90.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	DrawableObject* tableObject4 = AddObject(tableModel, tableShader, tableTransform4, true);

	auto tableTransform5 = std::make_shared<TransformationComposite>();
	tableTransform5->Add(std::make_shared<Translation>(glm::vec3(0.0f, -1.0f, 3.3f)));
	tableTransform5->Add(std::make_shared<Rotation>(-90.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	DrawableObject* tableObject5 = AddObject(tableModel, tableShader, tableTransform5, true);

	auto tableTransform6 = std::make_shared<TransformationComposite>();
	tableTransform6->Add(std::make_shared<Translation>(glm::vec3(0.0f, -1.0f, 5.1f)));
	tableTransform6->Add(std::make_shared<Rotation>(-90.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	DrawableObject* tableObject6 = AddObject(tableModel, tableShader, tableTransform6, true);

	Texture* tableTexture = AddTexture("textures/table.png");
	tableShader->Use();
	tableShader->SetUniform("textureUnitID", 0);

	tableObject1->SetTexture(tableTexture);
	tableObject2->SetTexture(tableTexture);
	tableObject3->SetTexture(tableTexture);
	tableObject4->SetTexture(tableTexture);
	tableObject5->SetTexture(tableTexture);
	tableObject6->SetTexture(tableTexture);

	// Set up the chairs
	auto chairTransform1 = std::make_shared<TransformationComposite>();
	chairTransform1->Add(std::make_shared<Translation>(glm::vec3(0.5f, -1.0f, 1.5f)));
	chairTransform1->Add(std::make_shared<Rotation>(-90.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	DrawableObject* chairObject1 = AddObject(chairModel, chairShader, chairTransform1, true);

	auto chairTransform2 = std::make_shared<TransformationComposite>();
	chairTransform2->Add(std::make_shared<Translation>(glm::vec3(0.5f, -1.0f, 3.3f)));
	chairTransform2->Add(std::make_shared<Rotation>(-90.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	DrawableObject* chairObject2 = AddObject(chairModel, chairShader, chairTransform2, true);

	auto chairTransform3 = std::make_shared<TransformationComposite>();
	chairTransform3->Add(std::make_shared<Translation>(glm::vec3(0.5f, -1.0f, 5.1f)));
	chairTransform3->Add(std::make_shared<Rotation>(-90.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	DrawableObject* chairObject3 = AddObject(chairModel, chairShader, chairTransform3, true);

	auto chairTransform4 = std::make_shared<TransformationComposite>();
	chairTransform4->Add(std::make_shared<Translation>(glm::vec3(2.5f, -1.0f, 1.5f)));
	chairTransform4->Add(std::make_shared<Rotation>(-90.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	DrawableObject* chairObject4 = AddObject(chairModel, chairShader, chairTransform4, true);

	auto chairTransform5 = std::make_shared<TransformationComposite>();
	chairTransform5->Add(std::make_shared<Translation>(glm::vec3(2.5f, -1.0f, 3.3f)));
	chairTransform5->Add(std::make_shared<Rotation>(-90.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	DrawableObject* chairObject5 = AddObject(chairModel, chairShader, chairTransform5, true);

	auto chairTransform6 = std::make_shared<TransformationComposite>();
	chairTransform6->Add(std::make_shared<Translation>(glm::vec3(2.5f, -1.0f, 5.1f)));
	chairTransform6->Add(std::make_shared<Rotation>(-90.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	DrawableObject* chairObject6 = AddObject(chairModel, chairShader, chairTransform6, true);

	Texture* chairTexture = AddTexture("textures/chair.png");
	chairShader->Use();
	chairShader->SetUniform("textureUnitID", 0);

	chairObject1->SetTexture(chairTexture);
	chairObject2->SetTexture(chairTexture);
	chairObject3->SetTexture(chairTexture);
	chairObject4->SetTexture(chairTexture);
	chairObject5->SetTexture(chairTexture);
	chairObject6->SetTexture(chairTexture);

	// Set up the whiteboard
	auto whiteboardTransform = std::make_shared<TransformationComposite>();
	whiteboardTransform->Add(std::make_shared<Translation>(glm::vec3(-3.8f, -1.0f, 3.5f)));
	DrawableObject* whiteboardObject = AddObject(whiteboardModel, whiteboardShader, whiteboardTransform, true);

	Texture* whiteboardTexture = AddTexture("textures/phong.png");
	whiteboardShader->Use();
	whiteboardShader->SetUniform("textureUnitID", 0);

	whiteboardObject->SetTexture(whiteboardTexture);

	AddPlaceable({ chairShader, chairModel, chairTexture });

	// Add login
	auto loginTransform = std::make_shared<TransformationComposite>();
	loginTransform->Add(std::make_shared<Translation>(glm::vec3(-3.6f, -0.5f, 6.0f)));
	loginTransform->Add(std::make_shared<Rotation>(90.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	loginTransform->Add(std::make_shared<Scale>(glm::vec3(0.5f)));

	AddObject(loginModel, loginShader, loginTransform, true);
}

void ClassroomScene::Update(float deltaTime)
{
}
