#include"Camera.h"
#include<algorithm>
#include<glm/gtc/matrix_transform.hpp>

Camera::Camera()
{
	Reset();
}

void Camera::Reset()
{
	yaw = 0.0f;
	pitch = 0.12f;
	radius = 7.2f;
	target = glm::vec3(0.0f, 0.62f, 0.0f);
	UpdatePosition();
}

void Camera::UpdatePosition()
{
	float horizontal = radius * glm::cos(pitch);
	position = target + glm::vec3(glm::sin(yaw) * horizontal,
		glm::sin(pitch) * radius, glm::cos(yaw) * horizontal);
}

glm::mat4 Camera::View() const
{
	return glm::lookAt(position, target, glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::mat4 Camera::Projection(float aspect) const
{
	return glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);
}

glm::vec3 Camera::Position() const
{
	return position;
}

void Camera::Orbit(float yawDelta, float pitchDelta)
{
	yaw += yawDelta;
	pitch = std::clamp(pitch + pitchDelta, -1.35f, 1.35f);
	UpdatePosition();
}

void Camera::Pan(float rightDelta, float upDelta)
{
	glm::vec3 forward = glm::normalize(target - position);
	glm::vec3 right = glm::normalize(glm::cross(forward, glm::vec3(0.0f, 1.0f, 0.0f)));
	target += right * rightDelta + glm::vec3(0.0f, upDelta, 0.0f);
	UpdatePosition();
}

void Camera::Zoom(float amount)
{
	radius = std::clamp(radius + amount, 3.5f, 14.0f);
	UpdatePosition();
}
