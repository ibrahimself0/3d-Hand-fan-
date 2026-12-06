#ifndef FAN_SHADER_CLASS_H
#define FAN_SHADER_CLASS_H

#include<glad/glad.h>
#include<glm/glm.hpp>
#include"shaderClass.h"

class FanShader : public Shader
{
public:
	FanShader(const char* vertexFile, const char* fragmentFile);

	void SetMatrices(const glm::mat4& model, const glm::mat4& view, const glm::mat4& projection);
	void SetCameraPosition(const glm::vec3& position);
	void SetLight(const glm::vec3& position, const glm::vec3& color);
	void SetLighting(bool enabled);
	void SetTextured(bool enabled);

private:
	GLuint modelLocation;
	GLuint viewLocation;
	GLuint projectionLocation;
	GLuint cameraLocation;
	GLuint lightPositionLocation;
	GLuint lightColorLocation;
	GLuint lightingLocation;
	GLuint texturedLocation;
};

#endif
