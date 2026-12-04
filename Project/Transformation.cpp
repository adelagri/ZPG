/*
* Adéla Grichová
* GRI0073
* ZPG 2026
*/

#include "Transformation.h"
#include <GLFW/glfw3.h>

Translation::Translation(const glm::vec3& offset) : offset(offset) {}

glm::mat4 Translation::GetMatrix() const
{
	return glm::translate(glm::mat4(1.0f), offset);
}

Rotation::Rotation(float angle, const glm::vec3& axis) : angle(angle), axis(axis) {}

glm::mat4 Rotation::GetMatrix() const
{
	return glm::rotate(glm::mat4(1.0f), glm::radians(angle), axis);
}

Scale::Scale(const glm::vec3& scale) : scale(scale) {}

glm::mat4 Scale::GetMatrix() const
{
	return glm::scale(glm::mat4(1.0f), scale);
}

DynamicRotation::DynamicRotation(float speed, const glm::vec3& axis) : speed(speed), axis(axis) {}

glm::mat4 DynamicRotation::GetMatrix() const
{
	float angle = speed * (float)glfwGetTime();	// Calculate the angle based on speed and elapsed time
	return glm::rotate(glm::mat4(1.0f), glm::radians(angle), axis);
}

TransformationComposite &TransformationComposite::Add(std::shared_ptr<Transformation> t)
{
	children.push_back(std::move(t));
	return *this;	// Returns reference to allow chaining of Add calls
}

glm::mat4 TransformationComposite::GetMatrix() const
{
	glm::mat4 M(1.0f);
	for (const auto& c : children)
		M = M * c->GetMatrix();
	return M;
}

DynamicTranslation::DynamicTranslation(const glm::vec3& a, const glm::vec3& b, const float speed)
	: a(a), b(b), duration(glm::length(glm::vec3(-2, -1, 5) - glm::vec3(2, -1, 4)) / speed), startTime(static_cast<float>(glfwGetTime()))
{
}

glm::mat4 DynamicTranslation::GetMatrix() const
{
	//duration = glm::length(glm::vec3(-2, -1, 5) - glm::vec3(2, -1, 4));

	float t = 0.0f;
	if (duration > 0) {
		t = static_cast<float>((glfwGetTime() - startTime) / duration);
	}
	else {
		t = 1.0f; // If duration is zero, we are already at the target position
	}

	if (t >= 1.0f) {
		t = 1.0f; // Clamp t to 1.0 if it exceeds the duration
	}
	
	glm::mat4 A = glm::mat4(glm::vec4(-1.0, 3.0, -3.0, 1.0),
		glm::vec4(3.0, -6.0, 3.0, 0),
		glm::vec4(-3.0, 3.0, 0, 0),
		glm::vec4(1, 0, 0, 0));

	glm::mat4x3 B = glm::mat4x3(glm::vec3(-2, -1, 5),
		glm::vec3(2, 0, 7),
		glm::vec3(1, 1, 5),
		glm::vec3(2, -1, 4));

	glm::vec4 parameters = glm::vec4(t * t * t, t * t, t, 1.0f);

	glm::vec3 p = parameters * A * glm::transpose(B);

	//glm::vec3 Xt = a + (b - a) * t;	// parameterized position between a and b based on t

	return glm::translate(glm::mat4(1), p);
}
