/*
* Adéla Grichová
* GRI0073
* ZPG 2026
*/

#version 400

in vec3 uv;

uniform samplerCube skybox;

out vec4 fragColor;

void main()
{
    fragColor = texture(skybox, uv) * vec4(0.3);    // without lighting, just the texture color
}