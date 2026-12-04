/*
* Adéla Grichová
* GRI0073
* ZPG 2026
*/

#include "Light.h"

Light::Light(LightType type, const glm::vec3& pos, float c, float l, float q,
	const glm::vec3& dir, float innerCutoff, float outerCutoff, const glm::vec3& color)
	: type(type), position(pos), con(c), lin(l), quad(q),
	direction(glm::length(dir) > 0.0f ? glm::normalize(dir) : dir),	// normalize the direction vector if it's not zero
	innerCutoff(innerCutoff), outerCutoff(outerCutoff), color(color)
{
}

Light Light::Point(const glm::vec3& pos, float c, float l, float q, const glm::vec3& color)
{
	return Light(LightType::Point, pos, c, l, q, glm::vec3(0.0f), 0.0f, 0.0f, color);
}

Light Light::Directional(const glm::vec3& dir, const glm::vec3& color)
{
	return Light(LightType::Directional, glm::vec3(0.0f), 0.0f, 0.0f, 0.0f, dir, 0.0f, 0.0f, color);
}

Light Light::Spot(const glm::vec3& pos, const glm::vec3& dir, float c, float l, float q,
	float innerDeg, float outerDeg, const glm::vec3& color)
{
	return Light(LightType::Spot, pos, c, l, q, dir, 
		glm::cos(glm::radians(innerDeg)), glm::cos(glm::radians(outerDeg)), color);
}

void Light::Attach(LightObserver* o)
{
	observers.push_back(o);
	o->Update(*this);
}

LightType Light::GetType() const
{
	return type;
}

const glm::vec3& Light::GetPosition() const
{
	return position;
}

const glm::vec3& Light::GetColor() const
{
	return color;
}

int Light::GetIndex() const
{
	return index;
}

float Light::GetConstant() const
{
	return con;
}

float Light::GetLinear() const
{
	return lin;
}

float Light::GetQuadratic() const
{
	return quad;
}

const glm::vec3& Light::GetDirection() const
{
	return direction;
}

float Light::GetInnerCutoff() const
{
	return innerCutoff;
}

float Light::GetOuterCutoff() const
{
	return outerCutoff;
}

void Light::SetPosition(const glm::vec3& p)
{
	if (p == position) {
		return;
	}

	position = p;
	Notify();
}

void Light::SetColor(const glm::vec3& c)
{
	color = c;
	Notify();
}

void Light::SetDirection(const glm::vec3& d)
{
	if (d == direction) {
		return;
	}

	direction = glm::normalize(d);
	Notify();
}

void Light::SetIndex(int i)
{
	index = i;
}

bool Light::IsOn() const
{
	return on;
}

void Light::SetOn(bool value)
{
	on = value;
	Notify();	// Notify observers that the light's on/off state has changed
}

void Light::Notify()
{
	for (auto* o : observers) {
		o->Update(*this);
	}
}
