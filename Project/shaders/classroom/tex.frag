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
    vec3 color;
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

// Common part: diffuse + specular contribution
vec3 DiffuseSpecular(Light light, vec3 l, vec3 n, vec3 v, vec3 surface, float intensity)
{
    vec3 Id = light.color * intensity;
    vec3 Is = light.color * intensity;
    vec3 rd = material.diffuse * surface;
    vec3 rs = vec3(material.specular);

    float cosAlpha = max(dot(l, n), 0.0);

    float specFactor = 0.0;
    if (cosAlpha > 0.0) {
        vec3 h = normalize(l + v);
        specFactor = pow(max(dot(n, h), 0.0), material.shininess);   // (n·h)^h
    }

    return Id * rd * cosAlpha + Is * rs * specFactor;
}

vec3 ComputePoint(Light light, vec3 n, vec3 viewDir, vec3 surface)
{
    vec3 toLightVector = normalize(light.position - worldPosition);
    float att = attenuation(distance(light.position, worldPosition),
                            light.constant, light.linear, light.quadratic);

    return DiffuseSpecular(light, toLightVector, n, viewDir, surface, att);
}

vec3 ComputeDirectional(Light light, vec3 n, vec3 viewDir, vec3 surface)
{
    vec3 toLightVector = normalize(-light.direction);
    return DiffuseSpecular(light, toLightVector, n, viewDir, surface, 1.0);     // no attenuation
}

vec3 ComputeSpot(Light light, vec3 n, vec3 viewDir, vec3 surface)
{
    vec3 toLightVector = normalize(light.position - worldPosition);

    float theta = dot(toLightVector, normalize(-light.direction));
    float eps = light.innerCutoff - light.outerCutoff;
    float spot = clamp((theta - light.outerCutoff) / eps, 0.0, 1.0);   // 1 inside the inner cone, 0 outside the outer cone, smooth transition in between

    float att = attenuation(distance(light.position, worldPosition),
                            light.constant, light.linear, light.quadratic);

    return DiffuseSpecular(light, toLightVector, n, viewDir, surface, att * spot);
}

void main()
{
    vec3 n = normalize(worldNormal);
    vec3 v = normalize(cameraPosition - worldPosition);
    vec3 surface = texture(textureUnitID, uv).rgb;

    // I_a · r_a
    vec3 Ia = vec3(0.3);
    vec3 ra = material.ambient * surface;
    vec3 I = Ia * ra;

    // Sum for all lights
    for (int i = 0; i < min(numberOfLights, MAX_LIGHTS); i++)
    {
        if (lights[i].on == 0) {
        continue;
        }
        if (lights[i].type == POINT_LIGHT) {
            I += ComputePoint(lights[i], n, v, surface);
        }
        else if (lights[i].type == DIRECTIONAL_LIGHT) {
            I += ComputeDirectional(lights[i], n, v, surface);
        }
        else if (lights[i].type == SPOT_LIGHT) {
            I += ComputeSpot(lights[i], n, v, surface);
        }
    }

    FragColor = vec4(min(I, vec3(1.0)), 1.0);
}