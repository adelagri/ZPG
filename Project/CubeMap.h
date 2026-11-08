// CubeMap.h
#pragma once
#include <array>
#include <glad/gl.h>

class CubeMap {
public:
	explicit CubeMap(const std::array<const char*, 6>& faces);
	~CubeMap();

	void Bind(int unit = 0) const;

private:
	GLuint id = 0;
};