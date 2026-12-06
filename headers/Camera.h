#ifndef CAMERA_CLASS_H
#define CAMERA_CLASS_H

#include<glm/glm.hpp>

class Camera
{
public:
	Camera();

	glm::mat4 View() const;
	glm::mat4 Projection(float aspect) const;
	glm::vec3 Position() const;

	void Orbit(float yawDelta, float pitchDelta);
	void Pan(float rightDelta, float upDelta);
	void Zoom(float amount);
	void Reset();

private:
	float yaw;
	float pitch;
	float radius;
	glm::vec3 target;
	glm::vec3 position;

	void UpdatePosition();
};

#endif
