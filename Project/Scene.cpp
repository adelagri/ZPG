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

void Scene::Update(float deltaTime)
{
    for (auto& l : lights) {
        if (l.followCamera) {   // If it's a spotlight that follows the camera, update its position and direction based on the camera's current state
            l.light->SetPosition(camera.GetEye());
            l.light->SetDirection(camera.GetFront());
        }
        else if (l.transform) { // If the light has a transformation, update its position
            l.light->SetPosition(glm::vec3(l.transform->GetMatrix() * glm::vec4(0, 0, 0, 1)));
        }
    }

	OnUpdate(deltaTime);  // Call the scene-specific update logic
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
		glStencilFunc(GL_ALWAYS, object.second, 0xFF);  // Set the stencil value for this object
		object.first->Draw();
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

void Scene::AddPlaceable(const Placeable& placeable)
{
	placeables.push_back(placeable);
}

DrawableObject* Scene::AddObject(Model* model, ShaderProgram* shader, std::shared_ptr<Transformation> transformation, bool identity, Texture* texture)
{
    if (identity) {
        objects.push_back({ std::make_unique<DrawableObject>(model, shader, transformation), identityIdx++ });
    } else {
        objects.push_back({ std::make_unique<DrawableObject>(model, shader, transformation), 0 });
	}

	DrawableObject* obj = objects.back().first.get();
	if (texture) {
		obj->SetTexture(texture);
	}

	return obj;
}

void Scene::AddLogin(glm::vec3 position, float scale)
{
    ShaderProgram* shader = AddShaderProgram("shaders/login.vert", "shaders/default.frag");
    Model* model = AddModel(login, LAYOUT_POS_NORMAL);

    auto t = std::make_shared<TransformationComposite>();
    t->Add(std::make_shared<Translation>(position));
    t->Add(std::make_shared<Scale>(glm::vec3(scale)));
    AddObject(model, shader, t, false);
}

Light* Scene::AddLight(Light light, std::shared_ptr<Transformation> transform, bool followCamera)
{
    SceneLight sl;
	sl.light = std::make_unique<Light>(std::move(light));
	sl.transform = std::move(transform);
    sl.light->SetIndex(static_cast<int>(lights.size()));   // Set the light's index to its position in the lights vector
    sl.followCamera = followCamera;

	lights.push_back(std::move(sl));    // creates a new SceneLight and adds it to the vector
    return lights.back().light.get();
}

void Scene::ConnectLights(ShaderProgram* shader)
{
	shader->Use();
    shader->SetUniform("numberOfLights", static_cast<int>(lights.size()), false);
    for (auto& l : lights) {
		l.light->Attach(shader);    // Attach the shader as an observer to the light
    }
}

void Scene::SetSkybox(Model* model, ShaderProgram* shader, const std::array<const char*, 6>& faces)
{
    skyboxTexture = std::make_unique<CubeMap>(faces);

	auto identity = std::make_shared<TransformationComposite>();   // without any transformation -> identity matrix
    skyboxObject = std::make_unique<DrawableObject>(model, shader, identity);

    shader->Use();
    shader->SetUniform("skybox", 0);   // sampler reads unit 0
}

void Scene::NextPlaceable()
{
    if (currentPlaceable + 1 > placeables.size()) {
        currentPlaceable = 0;
        printf("Placeable index reset to 0.\n");
    }
    else {
        currentPlaceable++;
		printf("Placeable index incremented to: %d\n", currentPlaceable);
    }
}

int Scene::Identify(double lastX, double lastY)
{
    GLbyte color[4];
    GLfloat depth;
    GLuint index;

    GLint x = (GLint)lastX;
    GLint y = (GLint)lastY;

    int newy = camera.GetResolution().y - y;    // OpenGL's origin is at the bottom-left corner, so we need to flip the y-coordinate

    // Read the pixel color, depth, and stencil index at the clicked position
    glReadPixels(x, newy, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, color);
    glReadPixels(x, newy, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);
    glReadPixels(x, newy, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &index);

	// if the depth is 1.0, it means the click was on the background, so we return index 0
    if (depth < 1) {
        return index;
    }
    return 0;
}

bool Scene::ConvertToWorld(double lastX, double lastY, glm::vec3& worldCoordinates)
{
    GLbyte color[4];
    GLfloat depth;
    GLuint index;

    GLint x = (GLint)lastX;
    GLint y = (GLint)lastY;

	int newy = camera.GetResolution().y - y;

	// Read the pixel color, depth, and stencil index at the clicked position
    glReadPixels(x, newy, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, color);
    glReadPixels(x, newy, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);
    glReadPixels(x, newy, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &index);

    printf("Clicked on pixel %d, %d, color %02hhx%02hhx%02hhx%02hhx, depth %f, stencil index %u\n", x, y, color[0], color[1], color[2], color[3], depth, index);
    
	// if the depth is 1.0, the click was on the background, so we return false
    if (depth < 1) {
        // screen coordinates + depth -> NDC -> clip space (inverse projection) -> eye space (inverse view) -> world space

        // NDC
        // we use viewport to map the window coordinates to NDC (x0 = 0; y0 = 0 -> bottom-left corner)
        // divided by width and height to normalize to [0, 1], then times 2 and minus 1 to map to [-1, 1]
        // ndc.x = 2·(winX − x0) / width − 1
        // ndc.y = 2·(winY − y0) / height − 1
        // ndc.z = 2·winZ − 1

        // (ndc.x, ndc.y, ndc.z, 1) -> add homogeneous coordinate for matrix multiplication

        // multiply by inverse projection matrix to get eye coordinates, then multiply by inverse view matrix to get world coordinates
        // vec4 obj = inverse(proj * view) * ndc;
        // inverse(proj * view) = inverse(view) * inverse(proj)

        // Finally, we divide by the w component to get the 3D world coordinates.
        // obj /= obj.w;

        glm::vec3 screenX = glm::vec3(x, newy, depth);
        glm::mat4 view = camera.GetViewMatrix();
        glm::mat4 projection = camera.GetProjectionMatrix();
        glm::vec4 viewPort = glm::vec4(0, 0, camera.GetResolution().x, camera.GetResolution().y);

        worldCoordinates = glm::unProject(screenX, view, projection, viewPort);

        printf("unProject [%f,%f,%f]\n", worldCoordinates.x, worldCoordinates.y, worldCoordinates.z);

        return true;
    }
    return false;
}

void Scene::PlaceAt(const glm::vec3& worldCoordinates)
{
    if (placeables.empty()) {
        printf("No placeables available to place.\n");
		return;
    }

	Placeable& placeable = placeables.at(currentPlaceable);

	auto transform = std::make_shared<TransformationComposite>();
	transform->Add(std::make_shared<Translation>(worldCoordinates));

    DrawableObject* obj = AddObject(placeable.model, placeable.shader, transform, true);

    if (placeable.texture != nullptr) {
        obj->SetTexture(placeable.texture);
        placeable.shader->Use();
        placeable.shader->SetUniform("textureUnitID", 0);
    }

    printf("Placed new object at coordinates: (%f, %f, %f)\n", worldCoordinates.x, worldCoordinates.y, worldCoordinates.z);

    placedCount++;
}

void Scene::Remove(int index)
{
    for (auto it = objects.begin(); it != objects.end(); ++it) {
        if (it->second == index) {
            objects.erase(it);
			printf("Removed object with index: %d\n", index);
            break;
        }
    }
}

void Scene::SpawnMoving(glm::vec3 source, glm::vec3 destination)
{
    if (placeables.empty()) {
        printf("No placeables available to place.\n");
        return;
    }

    printf("Spawning a moving object from (%f, %f, %f) to (%f, %f, %f)\n", source.x, source.y, source.z, destination.x, destination.y, destination.z);

    Placeable& placeable = placeables.at(currentPlaceable);

    auto transform = std::make_shared<TransformationComposite>();
    transform->Add(std::make_shared<DynamicTranslation>(source, destination, 2.0f));

    DrawableObject* obj = AddObject(placeable.model, placeable.shader, transform, true);

    if (placeable.texture != nullptr) {
        obj->SetTexture(placeable.texture);
        placeable.shader->Use();
        placeable.shader->SetUniform("textureUnitID", 0);
    }

    placedCount++;
}

void Scene::ToggleFlashlight()
{
    for (auto& l : lights) {
		if (l.followCamera) {                   // If it's a spotlight that follows the camera
			l.light->SetOn(!l.light->IsOn());   // toggle the light's on/off state
        }

    }
}
