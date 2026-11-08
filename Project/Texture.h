// Texture.h
#pragma once
#include <glad/gl.h>

class Texture {
public:
	explicit Texture(const char* path);   // loads the texture from the specified file path
	~Texture();

	void Bind(int unit = 0) const;         // activates the texture unit and binds the texture to it
	bool IsValid() const { return id != 0; }

private:
	GLuint id = 0;
};