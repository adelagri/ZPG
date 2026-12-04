/*
* Adéla Grichová
* GRI0073
* ZPG 2026
*/

#pragma once
#include <glad/gl.h> 

//Include GLFW  
#include <GLFW/glfw3.h>  

//Include the standard C++ headers  
#include <stdlib.h>
#include <stdio.h>
#include <fstream>
#include <string>
#include <iterator>
#include <iostream>
#include <vector>
#include <cstdlib>

#include "Model.h"
#include "Scene.h"
#include "Camera.h"
#include "Texture.h"
#include "SolarSystemScene.h"
#include "SphereScene.h"
#include "ForestScene.h"
#include "ClassroomScene.h"

#include "login.h"
#include "forest/bushes.h"
#include "forest/tree.h"
#include "forest/plain.h"
#include "forest/terrain.h"
#include "solarsystem/earth.h"
#include "solarsystem/sun.h"
#include "solarsystem/moon.h"
#include "solarsystem/solar_panel.h"
#include "solarsystem/rocket.h"
#include "clock.h"
#include "ground.h"
#include "triangle.h"
#include "sphere.h"
#include "suzi_flat.h"
#include "suzi_smooth.h"


//Include GLM  
#include <glm/vec3.hpp> // glm::vec3
#include <glm/vec4.hpp> // glm::vec4
#include <glm/mat4x4.hpp> // glm::mat4
#include <glm/gtc/matrix_transform.hpp> // glm::translate, glm::rotate, glm::scale, glm::perspective
#include <glm/gtc/type_ptr.hpp> // glm::value_ptr

//Include the standard C++ headers  
#include <stdlib.h>
#include <stdio.h>
#include <vector>
#include <ctime>
#include <cmath>

enum class Action {
	Select,
	Place,
	Remove,
	Move
};

class App
{
public:
	App();
	~App();

	static void GetVersionInfo();
	void Run();

private:
	GLFWwindow* window;
	int width = 1280, height = 960;

	Camera camera{ glm::vec3(0, 0, 5), glm::vec3(0, 0, 0)};

	bool looking = false;	// whether the user is currently looking around with the mouse
	double lastX = 0, lastY = 0;	// last mouse position

	std::vector<std::unique_ptr<Scene>> scenes;
	int currentSceneIndex = 0;

	void InitScenes();

	Action currentAction = Action::Select;	// current action to perform on the scene

	void SwitchAction();
	void HandleAction();

	bool hasFirstPosition = false;
	glm::vec3 firstPosition;

	bool flashlightOn = false;	// whether the flashlight is currently on

	void OnResize(int width, int height);
	void OnMouse(int button, int action);
	void OnCursor(double x, double y);

	static void ErrorCallback(int error, const char* description);
	static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
	static void WindowFocusCallback(GLFWwindow* window, int focused);
	static void WindowIconifyCallback(GLFWwindow* window, int iconified);
	static void WindowSizeCallback(GLFWwindow* window, int width, int height);
	static void CursorCallback(GLFWwindow* window, double x, double y);
	static void ButtonCallback(GLFWwindow* window, int button, int action, int mode);

	glm::mat4 Projection;
	glm::mat4 View;
	glm::mat4 ModelMatrix;
};

