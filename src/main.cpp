#include<iostream>
#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<glm/glm.hpp>

#include"Texture.h"
#include"FanShader.h"
#include"Fan.h"
#include"FanController.h"
#include"Camera.h"
#include"Controls.h"

namespace
{
	void FramebufferSizeCallback(GLFWwindow* window, int width, int height)
	{
		glViewport(0, 0, width, height);
	}

	void PrintControls()
	{
		std::cout << "Folding Hand Fan\n"
			<< "  O / C        open / close\n"
			<< "  + / -        adjust opening angle\n"
			<< "  Left mouse   orbit the scene\n"
			<< "  Right mouse  pan the scene\n"
			<< "  Arrow keys   move the camera\n"
			<< "  Scroll       zoom\n"
			<< "  L            toggle lighting\n"
			<< "  R            reset camera\n"
			<< "  Esc          exit\n";
	}
}

int main()
{
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(1000, 800, "Folding Hand Fan", NULL, NULL);
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);
	gladLoadGL();
	int framebufferWidth = 0;
	int framebufferHeight = 0;
	glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
	glViewport(0, 0, framebufferWidth, framebufferHeight);
	glfwSetFramebufferSizeCallback(window, FramebufferSizeCallback);
	glEnable(GL_DEPTH_TEST);

	FanShader shader("resources/Shaders/fan.vert", "resources/Shaders/fan.frag");
	Texture paper("resources/Textures/paper.png", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGBA, GL_UNSIGNED_BYTE);
	paper.texUnit(shader, "tex0", 0);

	Fan fan;
	FanController controller;
	Camera camera;
	bool lighting = true;
	Controls controls(window, camera, controller, lighting);
	PrintControls();

	double previousTime = glfwGetTime();
	while (!glfwWindowShouldClose(window))
	{
		double currentTime = glfwGetTime();
		float deltaTime = static_cast<float>(currentTime - previousTime);
		previousTime = currentTime;

		controls.Update(deltaTime);
		controller.Update(deltaTime);

		glClearColor(0.06f, 0.09f, 0.13f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		shader.Activate();
		shader.SetCameraPosition(camera.Position());
		shader.SetLight(glm::vec3(3.0f, 4.5f, 6.0f), glm::vec3(1.0f, 0.94f, 0.82f));
		shader.SetLighting(lighting);
		paper.Bind();

		int width = 0;
		int height = 0;
		glfwGetFramebufferSize(window, &width, &height);
		float aspect = height > 0 ? static_cast<float>(width) / height : 1.0f;

		fan.Render(shader, camera.View(), camera.Projection(aspect),
			glm::mat4(1.0f), controller.OpeningAngle());

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	fan.Delete();
	paper.Delete();
	shader.Delete();
	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}
