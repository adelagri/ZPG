/*
* Adéla Grichová
* GRI0073
* ZPG 2026
*/

#version 400

in vec3 position;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

out vec3 uv;

void main()
{
    uv = position;  // local position in the cube, used for texture lookup

    mat4 viewNoTranslation = mat4(mat3(viewMatrix));    // remove translation from the view matrix, only rotation is needed for the skybox

    gl_Position = projectionMatrix * viewNoTranslation * modelMatrix * vec4(position, 1.0);
}