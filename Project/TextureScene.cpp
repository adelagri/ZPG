/*
* Adéla Grichová
* GRI0073
* ZPG 2026
*/

#include "TextureScene.h"
#include "skybox.h"
#include "plain.h"
#include "shrek.h"
#include "login.h"

TextureScene::TextureScene(Camera& camera) : Scene(camera), light(glm::vec3(0.0f, 0.1f, 0.0f), 1.0f, 0.35f, 0.45f)
{
	//ShaderProgram* skyShader = AddShaderProgram("shaders/sky.vert", "shaders/texture/sky_tex.frag");
	ShaderProgram* skyShader = AddShaderProgram("shaders/texture/skybox.vert", "shaders/texture/skybox_tex.frag");
	ShaderProgram* plainShader = AddShaderProgram("shaders/texture/plain.vert", "shaders/texture/plain_tex_const.frag");
	ShaderProgram* shrekShader = AddShaderProgram("shaders/texture/shrek.vert", "shaders/texture/shrek_tex.frag");
	ShaderProgram* loginShader = AddShaderProgram("shaders/login.vert", "shaders/default.frag");

	Model* skyModel = AddModel(skybox, LAYOUT_POS_NORMAL_TEXCOORD);
	Model* plainModel = AddModel(plain, LAYOUT_POS_NORMAL_TEXCOORD);
	Model* shrekModel = AddModel(shrek, LAYOUT_POS_NORMAL_TEXCOORD);
	Model* loginModel = AddModel(login, LAYOUT_POS_NORMAL);

	SetSkybox(skyModel, skyShader, {
		"textures/cubemap/posx.jpg",   // +X
		"textures/cubemap/negx.jpg",    // -X
		"textures/cubemap/posy.jpg",     // +Y
		"textures/cubemap/negy.jpg",  // -Y
		"textures/cubemap/posz.jpg",   // +Z
		"textures/cubemap/negz.jpg"     // -Z
	});

	auto plainTransform = std::make_shared<TransformationComposite>();
	plainTransform->Add(std::make_shared<Translation>(glm::vec3(0.0f, -1.0f, 0.0f)));
	plainTransform->Add(std::make_shared<Scale>(glm::vec3(60.0f, 1.0f, 60.0f)));

	Texture* plainTexture = AddTexture("textures/grass.png");
	plainShader->Use();
	plainShader->SetUniform("textureUnitID", 0);

	DrawableObject* plainObject = AddObject(plainModel, plainShader, plainTransform, false);
	plainObject->SetTexture(plainTexture);

	auto shrekTransform = std::make_shared<TransformationComposite>();
	shrekTransform->Add(std::make_shared<Translation>(glm::vec3(2.0f, -1.0f, 5.0f)));
	shrekTransform->Add(std::make_shared<Scale>(glm::vec3(1.0f)));

	Texture* shrekTexture = AddTexture("textures/shrek.png");
	shrekShader->Use();
	shrekShader->SetUniform("textureUnitID", 0);

	DrawableObject* shrekObject = AddObject(shrekModel, shrekShader, shrekTransform, true);
	shrekObject->SetTexture(shrekTexture);

	auto loginTransform = std::make_shared<TransformationComposite>();
	loginTransform->Add(std::make_shared<Translation>(glm::vec3(0.0f, 0.0f, 5.0f)));
	loginTransform->Add(std::make_shared<Scale>(glm::vec3(0.5f)));

	AddObject(loginModel, loginShader, loginTransform, true);
}

void TextureScene::Update(float deltaTime)
{
}
