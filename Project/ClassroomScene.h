/*
* Adéla Grichová
* GRI0073
* ZPG 2026
*/

#pragma once

#include "Scene.h"
#include "Light.h"

class ClassroomScene : public Scene
{
public:
    ClassroomScene(Camera& camera);
    ~ClassroomScene() override = default;
    void OnUpdate(float deltaTime) override;
};