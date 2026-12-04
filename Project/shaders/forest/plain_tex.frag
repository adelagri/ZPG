/*
* Adéla Grichová
* GRI0073
* ZPG 2026
*/

#version 460 core

#define MAX_LIGHTS 10

#define POINT_LIGHT 0
#define DIRECTIONAL_LIGHT 1
#define SPOT_LIGHT 2

struct Light {
	int type;
	vec3 position;
	vec3 direction;
	float constant;
	float linear;
	float quadratic;
	float innerCutoff;  // cosine of inner cutoff angle (in radians)
	float outerCutoff;  // cosine of outer cutoff angle (in radians)
    int on;             // 1 = light on, 0 = light off
};

struct Material {
    float ambient;
    float diffuse;
    float specular;
    float shininess;
};
uniform Material material;

uniform Light lights[MAX_LIGHTS];
uniform int numberOfLights;

uniform vec3 cameraPosition;
in vec3 worldPosition;
in vec3 worldNormal;
in vec2 uv;
uniform sampler2D textureUnitID;

out vec4 FragColor;

// Point light attenuation calculation
float attenuation(float d, float c, float l, float q)
{
    // d = distance from the light to the fragment
    // c = constant attenuation factor
    // l = linear attenuation factor
    // q = quadratic attenuation factor
    float att = 1.0/ (c + l*d + q*d*d);
    return clamp(att , 0.0 , 1.0);
}

// Common part: diffuse + specular contribution for the given light direction
vec3 DiffuseSpecular(vec3 lightToVector, vec3 n, vec3 viewDir, vec3 surface)
{
    float diff = max(dot(lightToVector, n), 0.0);

    float spec = 0.0;
    if (diff > 0.0)
    {
        vec3 h = normalize(lightToVector + viewDir);
        spec = pow(max(dot(n, h), 0.0), material.shininess);
    }
    return diff * surface * material.diffuse + spec * material.specular;
}

vec3 ComputePoint(Light light, vec3 n, vec3 viewDir, vec3 surface)
{
    vec3 lightToVector = normalize(light.position - worldPosition);
    float att = attenuation(distance(light.position, worldPosition),
                            light.constant, light.linear, light.quadratic);
    return att * DiffuseSpecular(lightToVector, n, viewDir, surface);
}

vec3 ComputeDirectional(Light light, vec3 n, vec3 viewDir, vec3 surface)
{
    vec3 lightToVector = normalize(-light.direction); // direction to light source is opposite to the light's direction
    return DiffuseSpecular(lightToVector, n, viewDir, surface);     // no attenuation
}

vec3 ComputeSpot(Light light, vec3 n, vec3 viewDir, vec3 surface)
{
    vec3 lightToVector = normalize(light.position - worldPosition);

    // theta = cosine of the angle between the reflector's direction and the vector from the light to the fragment
    float theta = dot(lightToVector, normalize(-light.direction));
    float eps = light.innerCutoff - light.outerCutoff;
    float spot = clamp((theta - light.outerCutoff) / eps, 0.0, 1.0);   // 1 inside the inner cone, 0 outside the outer cone, smooth transition in between

    float att = attenuation(distance(light.position, worldPosition),
                            light.constant, light.linear, light.quadratic);
    return (att * spot * DiffuseSpecular(lightToVector, n, viewDir, surface));
}

void main()
{
    vec3 n = normalize(worldNormal);
    vec3 viewDir = normalize(cameraPosition - worldPosition);
    vec3 surface = texture(textureUnitID, uv).rgb;

    vec3 result = vec3(0.3) * material.ambient;   // Ambient

    for (int i = 0; i < min(numberOfLights, MAX_LIGHTS); i++)
    {
        if (lights[i].on == 0) continue;    // Skip lights that are turned off

        if (lights[i].type == POINT_LIGHT)
            result += ComputePoint(lights[i], n, viewDir, surface);
        else if (lights[i].type == DIRECTIONAL_LIGHT)
            result += ComputeDirectional(lights[i], n, viewDir, surface);
        else if (lights[i].type == SPOT_LIGHT)
            result += ComputeSpot(lights[i], n, viewDir, surface);
    }

    FragColor = vec4(min(result, vec3(1.0)), 1.0);
}