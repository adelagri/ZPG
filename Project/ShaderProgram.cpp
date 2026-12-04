/*
* Adéla Grichová
* GRI0073
* ZPG 2026
*/

#include "ShaderProgram.h"
#include "Camera.h"

ShaderProgram::ShaderProgram(const char* vertexPath, const char* fragmentPath)
{
	VertexShader = new Shader(GL_VERTEX_SHADER, vertexPath);
	FragmentShader = new Shader(GL_FRAGMENT_SHADER, fragmentPath);

	Id = glCreateProgram();
	glAttachShader(Id, FragmentShader->GetID());
	glAttachShader(Id, VertexShader->GetID());

	glBindAttribLocation(Id, ATTR_POSITION, "position");
	glBindAttribLocation(Id, ATTR_COLOR, "color");
	glBindAttribLocation(Id, ATTR_NORMAL, "normal");
	glBindAttribLocation(Id, ATTR_TEXCOORD, "uvCoord");

	glLinkProgram(Id);

	GLint success;
	glGetProgramiv(Id, GL_LINK_STATUS, &success);
	if (!success)
	{
		char infoLog[512];
		glGetProgramInfoLog(Id, 512, nullptr, infoLog);
		std::cerr << "Program link error: " << infoLog << std::endl;
		delete VertexShader;
		delete FragmentShader;
		glDeleteShader(Id);
		exit(1);
	}

	delete VertexShader;
	delete FragmentShader;
}

ShaderProgram::~ShaderProgram()
{
	glDeleteProgram(Id);
}

void ShaderProgram::Use()
{
	glUseProgram(Id);
}

void ShaderProgram::SetUniform(const char* name, int value, bool required)
{
	GLint location = glGetUniformLocation(Id, name);
	if (location == -1 && required)
	{
		std::cerr << "Error: uniform '" << name << "' not found in shader program." << std::endl;
	}
	glUniform1i(location, value);
}

void ShaderProgram::SetUniform(const char* name, float value, bool required)
{
	GLint location = glGetUniformLocation(Id, name);
	if (location == -1 && required)
	{
		std::cerr << "Error: uniform '" << name << "' not found in shader program." << std::endl;
	}
	glUniform1f(location, value);
}

void ShaderProgram::SetUniform(const char* name, const glm::vec3& value, bool required)
{
	GLint location = glGetUniformLocation(Id, name);
	if (location == -1 && required)
	{
		std::cerr << "Error: uniform '" << name << "' not found in shader program." << std::endl;
	}
	glUniform3f(location, value.x, value.y, value.z);
}

void ShaderProgram::SetUniform(const char* name, const glm::mat4& matrix)
{
	GLint location = glGetUniformLocation(Id, name);
	if (location == -1)
	{
		std::cerr << "Error: uniform '" << name << "' not found in shader program." << std::endl;
	}
	glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(matrix));
}

void ShaderProgram::Update(const Camera& camera)
{
	Use();	// Use the shader program before setting uniforms
	SetUniform("viewMatrix", camera.GetViewMatrix());
	SetUniform("projectionMatrix", camera.GetProjectionMatrix());
	SetUniform("cameraPosition", camera.GetEye(), false);
}

void ShaderProgram::Update(const Light& light)
{
	Use();

	/*
	struct Light {
		int type;
		vec3 position;
		vec3 color;
		vec3 direction;
		float constant;
		float linear;
		float quadratic;
		float innerCutoff;
		float outerCutoff;
		int on;
	};
	*/

	const std::string p = "lights[" + std::to_string(light.GetIndex()) + "].";
	SetUniform((p + "type").c_str(), static_cast<int>(light.GetType()), false);
	SetUniform((p + "position").c_str(), light.GetPosition(), false);
	SetUniform((p + "color").c_str(), light.GetColor(), false);
	SetUniform((p + "direction").c_str(), light.GetDirection(), false);
	SetUniform((p + "constant").c_str(), light.GetConstant(), false);
	SetUniform((p + "linear").c_str(), light.GetLinear(), false);
	SetUniform((p + "quadratic").c_str(), light.GetQuadratic(), false);
	SetUniform((p + "innerCutoff").c_str(), light.GetInnerCutoff(), false);
	SetUniform((p + "outerCutoff").c_str(), light.GetOuterCutoff(), false);
	SetUniform((p + "on").c_str(), light.IsOn() ? 1 : 0, false);
}
