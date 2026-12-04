/*
* Adéla Grichová
* GRI0073
* ZPG 2026
*/

#pragma once

#include "Scene.h"
#include "Light.h"

class SolarSystemScene : public Scene
{
public:
    SolarSystemScene(Camera& camera);
    ~SolarSystemScene() override = default;

    void OnUpdate(float deltaTime) override;
};

