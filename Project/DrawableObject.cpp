/*
* Adéla Grichová
* GRI0073
* ZPG 2026
*/

#include "DrawableObject.h"
#include <glm/glm.hpp>

DrawableObject::DrawableObject(Model* model, ShaderProgram* shader, std::shared_ptr<Transformation> transformation)
{
	this->model = model;
	this->shader = shader;
	this->transformation = std::move(transformation);
}

void DrawableObject::Draw()
{
	shader->Use();
	if (texture) {
		texture->Bind(0);	// Bind the texture to texture unit 0
		shader->SetUniform("textureUnitID", 0, false);	// Set the texture unit uniform in the shader
	}
	shader->SetUniform("modelMatrix", transformation->GetMatrix());
	shader->SetUniform("material.ambient", material.ambient, false);
	shader->SetUniform("material.diffuse", material.diffuse, false);
	shader->SetUniform("material.specular", material.specular, false);
	shader->SetUniform("material.shininess", material.shininess, false);
	model->Draw();
}

void DrawableObject::SetMaterial(const Material& m)
{
	material = m;
}

void DrawableObject::SetTexture(Texture* tex)
{
	texture = tex;
}
