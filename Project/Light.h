/*
* Adéla Grichová
* GRI0073
* ZPG 2026
*/

#pragma once
#include <vector>
#include <glm/glm.hpp>

#include "LightObserver.h"

enum class LightType
{
	Point = 0,
	Directional = 1,
	Spot = 2
};

class Light
{
public:
	Light(LightType type, const glm::vec3& pos, float c, float l, float q, 
		const glm::vec3& dir, float innerCutoff, float outerCutoff,
		const glm::vec3& color = glm::vec3(1.0f));	// color defaults to white, optional parameter

	static Light Point(const glm::vec3& pos, float c, float l, float q, const glm::vec3& color = glm::vec3(1.0f));
	static Light Directional(const glm::vec3& dir, const glm::vec3& color = glm::vec3(1.0f));
	static Light Spot(const glm::vec3& pos, const glm::vec3& dir, float c, float l, float q,
		float innerDeg, float outerDeg, const glm::vec3& color = glm::vec3(1.0f));

	~Light() = default;

    void Attach(LightObserver* o);

	LightType GetType() const;
	const glm::vec3& GetPosition() const;
	const glm::vec3& GetColor() const;
	int GetIndex() const;
	float GetConstant() const;
	float GetLinear() const;
	float GetQuadratic() const;
	const glm::vec3& GetDirection() const;
	// cosine of the inner and outer cutoff angles in radians
	float GetInnerCutoff() const;
	float GetOuterCutoff() const;

	void SetPosition(const glm::vec3& p);
	void SetColor(const glm::vec3& c);
	void SetDirection(const glm::vec3& d);
	void SetIndex(int i);

	bool IsOn() const;		// Get the light's on/off state
	void SetOn(bool value);	// Set the on/off state and notify observers
	
private:
	std::vector<LightObserver*> observers; // List of observers to notify when the light changes
	void Notify();	// Notify all observers

	LightType type = LightType::Point;
	glm::vec3 position;
	glm::vec3 color;
	float con, lin, quad;	// Attenuation factors
	glm::vec3 direction = glm::vec3(0.0f, -1.0f, 0.0f);
	float innerCutoff = 1.0f;
	float outerCutoff = 1.0f;
	bool on = true;
	int index = -1;	// Index of the light in the scene's light vector, used for shader uniform naming
};

