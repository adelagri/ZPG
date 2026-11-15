/*
* Adéla Grichová
* GRI0073
* ZPG 2026
*/

#pragma once
#include <vector>
#include <memory>

#include "DrawableObject.h"
#include "ShaderProgram.h"
#include "Model.h"
#include "Camera.h"
#include "Texture.h"
#include "CubeMap.h"

// Represents an object that can be placed in the scene
struct Placeable
{
	ShaderProgram* shader;  // doesn't own the shader, just a reference to it
    Model* model;
	Texture* texture;   // may be nullptr if the object has no texture
};

class Scene {
public:
    virtual ~Scene() = default;

    virtual void Update(float deltaTime) {}        // Update the scene (light, clock, ...)
    virtual glm::vec3 ClearColor() const;

    void Draw();
    DrawableObject* AddObject(Model* model, ShaderProgram* shader, std::shared_ptr<Transformation> transformation, bool identity);


    void NextPlaceable();
    int Identify(double lastX, double lastY);
    bool ConvertToWorld(double lastX, double lastY, glm::vec3& worldCoordinates);

    void PlaceAt(const glm::vec3& worldCoordinates);
    void Remove(int index);
    void SpawnMoving(glm::vec3 source, glm::vec3 destination);

protected:
    Scene(Camera& camera) : camera(camera) {}

    template <size_t N>
    Model* AddModel(const float(&data)[N], const VertexLayout& layout);
    ShaderProgram* AddShaderProgram(const char* vert, const char* frag);
	Texture* AddTexture(const char* path);
	void AddPlaceable(const Placeable& placeable);
    void AddLogin(glm::vec3 position, float scale);

    void SetSkybox(Model* model, ShaderProgram* shader, const std::array<const char*, 6>& faces);

private:
    Camera& camera;
    std::vector<std::unique_ptr<ShaderProgram>> shaderPrograms;
    std::vector<std::unique_ptr<Model>> models;
	std::vector<std::unique_ptr<Texture>> textures;
    std::unique_ptr<CubeMap> skyboxTexture;
    std::unique_ptr<DrawableObject> skyboxObject;
    std::vector<std::pair<std::unique_ptr<DrawableObject>, int>> objects;
	std::vector<Placeable> placeables;  // List of placeable objects in the scene

	int identityIdx = 1; // Unique identifier for each object in the scene, used for stencil buffer operations
	int currentPlaceable = 0;   // Index of the currently selected placeable object
	int placedCount = 0;
};

template <size_t N>
Model* Scene::AddModel(const float(&data)[N], const VertexLayout& layout) {
    models.push_back(std::make_unique<Model>(data, N / layout.floatsPerVertex, layout));
    return models.back().get();
}