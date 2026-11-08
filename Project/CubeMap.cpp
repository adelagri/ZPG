#include "CubeMap.h"
#include "stb_image.h"
#include <iostream>

CubeMap::CubeMap(const std::array<const char*, 6>& faces)
{
	glGenTextures(1, &id);
	glBindTexture(GL_TEXTURE_CUBE_MAP, id);
	stbi_set_flip_vertically_on_load(false);   // do not flip the images for cube maps

	// Load each file and assign it to the corresponding face of the cube map
	for (int i = 0; i < 6; i++) {
		int w, h, ch;
		unsigned char* data = stbi_load(faces[i], &w, &h, &ch, 4);
		glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);	// GL_TEXTURE_CUBE_MAP_POSITIVE_X + i - the target for the i-th face of the cube map (up to _NEGATIVE_Z)
		stbi_image_free(data);
	}
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
}

CubeMap::~CubeMap()
{
	if (id != 0) {
		glDeleteTextures(1, &id);	// delete the cube map texture if it was created
	}
}

void CubeMap::Bind(int unit) const
{
	glActiveTexture(GL_TEXTURE0 + unit);
	glBindTexture(GL_TEXTURE_CUBE_MAP, id);
}
