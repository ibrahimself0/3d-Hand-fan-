#include"Controls.h"
#include"Camera.h"
#include"FanController.h"
#include<GLFW/glfw3.h>

Controls::Controls(GLFWwindow* window, Camera& camera, FanController& fan, bool& lighting)
	: window(window), camera(camera), fan(fan), lighting(lighting),
	  leftDragging(false), rightDragging(false), lastMouseX(0.0), lastMouseY(0.0)
{
	glfwSetWindowUserPointer(window, this);
	glfwSetKeyCallback(window, KeyCallback);
	glfwSetMouseButtonCallback(window, MouseButtonCallback);
	glfwSetCursorPosCallback(window, CursorCallback);
	glfwSetScrollCallback(window, ScrollCallback);
}

void Controls::KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	Controls* controls = static_cast<Controls*>(glfwGetWindowUserPointer(window));
	if (controls == nullptr)
	{
		return;
	}

	if (action == GLFW_PRESS || action == GLFW_REPEAT)
	{
		switch (key)
		{
		case GLFW_KEY_O:
			controls->fan.Open();
			break;
		case GLFW_KEY_C:
			controls->fan.Close();
			break;
		case GLFW_KEY_EQUAL:
		case GLFW_KEY_KP_ADD:
			controls->fan.Increase(5.0f);
			break;
		case GLFW_KEY_MINUS:
		case GLFW_KEY_KP_SUBTRACT:
			controls->fan.Decrease(5.0f);
			break;
		default:
			break;
		}
	}

	if (action == GLFW_PRESS)
	{
		switch (key)
		{
		case GLFW_KEY_L:
			controls->lighting = !controls->lighting;
			break;
		case GLFW_KEY_R:
			controls->camera.Reset();
			break;
		case GLFW_KEY_ESCAPE:
			glfwSetWindowShouldClose(window, GLFW_TRUE);
			break;
		default:
			break;
		}
	}
}

void Controls::MouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
{
	Controls* controls = static_cast<Controls*>(glfwGetWindowUserPointer(window));
	if (controls == nullptr)
	{
		return;
	}

	if (action == GLFW_PRESS)
	{
		glfwGetCursorPos(window, &controls->lastMouseX, &controls->lastMouseY);
		controls->leftDragging = button == GLFW_MOUSE_BUTTON_LEFT;
		controls->rightDragging = button == GLFW_MOUSE_BUTTON_RIGHT;
	}
	else if (action == GLFW_RELEASE)
	{
		controls->leftDragging = false;
		controls->rightDragging = false;
	}
}

void Controls::CursorCallback(GLFWwindow* window, double x, double y)
{
	Controls* controls = static_cast<Controls*>(glfwGetWindowUserPointer(window));
	if (controls == nullptr || (!controls->leftDragging && !controls->rightDragging))
	{
		return;
	}

	float dx = static_cast<float>(x - controls->lastMouseX);
	float dy = static_cast<float>(y - controls->lastMouseY);
	controls->lastMouseX = x;
	controls->lastMouseY = y;

	if (controls->leftDragging)
	{
		controls->camera.Orbit(dx * 0.007f, -dy * 0.007f);
	}
	else if (controls->rightDragging)
	{
		controls->camera.Pan(-dx * 0.006f, dy * 0.006f);
	}
}

void Controls::ScrollCallback(GLFWwindow* window, double xOffset, double yOffset)
{
	Controls* controls = static_cast<Controls*>(glfwGetWindowUserPointer(window));
	if (controls != nullptr)
	{
		controls->camera.Zoom(static_cast<float>(-yOffset) * 0.35f);
	}
}

void Controls::Update(float deltaTime)
{
	float speed = 2.2f * deltaTime;
	float horizontal = 0.0f;
	float vertical = 0.0f;

	if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
	{
		horizontal -= speed;
	}
	if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
	{
		horizontal += speed;
	}
	if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
	{
		vertical += speed;
	}
	if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
	{
		vertical -= speed;
	}

	if (horizontal != 0.0f || vertical != 0.0f)
	{
		camera.Pan(horizontal, vertical);
	}
}
