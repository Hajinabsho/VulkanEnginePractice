#include "lve_window.h"
#include <stdexcept>

namespace lve {

	//Allow const intialization instead of using assignment
	LveWindow::LveWindow(int w, int h, std::string name) : width{ w }, height{ h }, windowName{ name } {
		initWindow();
	}



	LveWindow::~LveWindow()
	{
		glfwDestroyWindow(window);
		//Make sure to terminate
		glfwTerminate();
	}

	void LveWindow::createWindowSurface(VkInstance instance, VkSurfaceKHR* surface)
	{
		if (glfwCreateWindowSurface(instance, window, nullptr, surface) != VK_SUCCESS) {
			throw std::runtime_error("failed to create window surface");
		}
	}

	void LveWindow::initWindow()
	{
		//In order to use glfw must be intialized first
		glfwInit();
		//Dont create openGL context. We are gonna use for Vulkan we will not use OpenGl
		glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
		//Will custom manage window size
		glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

		window = glfwCreateWindow(width, height, windowName.c_str(), nullptr, nullptr);

	}

}
