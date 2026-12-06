#include"FanShader.h"

FanShader::FanShader(const char* vertexFile, const char* fragmentFile)
	: Shader(vertexFile, fragmentFile)
{
	modelLocation = glGetUniformLocation(ID, "uModel");
	viewLocation = glGetUniformLocation(ID, "uView");
	projectionLocation = glGetUniformLocation(ID, "uProjection");
	cameraLocation = glGetUniformLocation(ID, "uCameraPosition");
	lightPositionLocation = glGetUniformLocation(ID, "uLightPosition");
	lightColorLocation = glGetUniformLocation(ID, "uLightColor");
	lightingLocation = glGetUniformLocation(ID, "uLighting");
	texturedLocation = glGetUniformLocation(ID, "uTextured");
}

void FanShader::SetMatrices(const glm::mat4& model, const glm::mat4& view, const glm::mat4& projection)
{
	glUniformMatrix4fv(modelLocation, 1, GL_FALSE, &model[0][0]);
	glUniformMatrix4fv(viewLocation, 1, GL_FALSE, &view[0][0]);
	glUniformMatrix4fv(projectionLocation, 1, GL_FALSE, &projection[0][0]);
}

void FanShader::SetCameraPosition(const glm::vec3& position)
{
	glUniform3fv(cameraLocation, 1, &position[0]);
}

void FanShader::SetLight(const glm::vec3& position, const glm::vec3& color)
{
	glUniform3fv(lightPositionLocation, 1, &position[0]);
	glUniform3fv(lightColorLocation, 1, &color[0]);
}

void FanShader::SetLighting(bool enabled)
{
	glUniform1i(lightingLocation, enabled ? 1 : 0);
}

void FanShader::SetTextured(bool enabled)
{
	glUniform1i(texturedLocation, enabled ? 1 : 0);
}
