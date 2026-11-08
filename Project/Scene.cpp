/*
* Adéla Grichová
* GRI0073
* ZPG 2026
*/

#include "Scene.h"
#include "login.h"

glm::vec3 Scene::ClearColor() const
{
	return {0, 0, 0};
}

void Scene::Draw()
{
	if (skyboxObject) { // Draw the skybox first
		glDepthMask(GL_FALSE);  // Disable writing to the depth buffer
        skyboxTexture->Bind(0);
        skyboxObject->Draw();
		glDepthMask(GL_TRUE);   // Re-enable writing to the depth buffer
    }

	for (auto& object : objects) {
		object->Draw();
	}
}

ShaderProgram* Scene::AddShaderProgram(const char* vert, const char* frag)
{
    shaderPrograms.push_back(std::make_unique<ShaderProgram>(vert, frag));
    ShaderProgram* shader = shaderPrograms.back().get();
    camera.Attach(shader);
    return shader;
}

Texture* Scene::AddTexture(const char* path)
{
    textures.push_back(std::make_unique<Texture>(path));
    return textures.back().get();
}

DrawableObject* Scene::AddObject(Model* model, ShaderProgram* shader, std::shared_ptr<Transformation> transformation)
{
    objects.push_back(std::make_unique<DrawableObject>(model, shader, transformation));
    return objects.back().get();
}

void Scene::AddLogin(glm::vec3 position, float scale)
{
    ShaderProgram* shader = AddShaderProgram("shaders/login.vert", "shaders/default.frag");
    Model* model = AddModel(login, LAYOUT_POS_NORMAL);

    auto t = std::make_shared<TransformationComposite>();
    t->Add(std::make_shared<Translation>(position));
    t->Add(std::make_shared<Scale>(glm::vec3(scale)));
    AddObject(model, shader, t);
}

void Scene::SetSkybox(Model* model, ShaderProgram* shader, const std::array<const char*, 6>& faces)
{
    skyboxTexture = std::make_unique<CubeMap>(faces);

	auto identity = std::make_shared<TransformationComposite>();   // without any transformation -> identity matrix
    skyboxObject = std::make_unique<DrawableObject>(model, shader, identity);

    shader->Use();
    shader->SetUniform("skybox", 0);   // sampler reads unit 0
}
