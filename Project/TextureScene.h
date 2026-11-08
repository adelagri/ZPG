/*
* Adéla Grichová
* GRI0073
* ZPG 2026
*/

#pragma once

#include "Scene.h"
#include "Light.h"

class TextureScene : public Scene
{
public:
    TextureScene(Camera& camera);
    ~TextureScene() override = default;
    void Update(float deltaTime) override;

private:
    Light light;
};

