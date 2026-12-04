/*
* Adéla Grichová
* GRI0073
* ZPG 2026
*/

#pragma once
#include "Model.h"
#include "Material.h"
#include "Texture.h"
#include "ShaderProgram.h"
#include "Transformation.h"
#include "Camera.h"

class DrawableObject
{
public:
	DrawableObject(Model* model, ShaderProgram* shader, std::shared_ptr<Transformation> transformation);
	void Draw();

	void SetMaterial(const Material& m);
	void SetTexture(Texture* tex);

	std::shared_ptr<Transformation> transformation; // Transformation component for the object

private:
	Model* model;
	ShaderProgram* shader;
	Material material;
	Texture* texture = nullptr;	// Optional texture for the object
};

