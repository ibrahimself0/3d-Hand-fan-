#ifndef CONTROLS_CLASS_H
#define CONTROLS_CLASS_H

struct GLFWwindow;

class Camera;
class FanController;

class Controls
{
public:
	Controls(GLFWwindow* window, Camera& camera, FanController& fan, bool& lighting);

	void Update(float deltaTime);

private:
	GLFWwindow* window;
	Camera& camera;
	FanController& fan;
	bool& lighting;
	bool leftDragging;
	bool rightDragging;
	double lastMouseX;
	double lastMouseY;

	static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
	static void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
	static void CursorCallback(GLFWwindow* window, double x, double y);
	static void ScrollCallback(GLFWwindow* window, double xOffset, double yOffset);
};

#endif
