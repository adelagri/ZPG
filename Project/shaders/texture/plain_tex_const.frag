/*
* Adéla Grichová
* GRI0073
* ZPG 2026
*/

#version 400

in vec2 uv;

uniform sampler2D textureUnitID;

out vec4 fragColor;

void main()
{
    vec3 baseColor = (texture(textureUnitID, uv)).rgb;

    fragColor = vec4(baseColor, 1.0);
}