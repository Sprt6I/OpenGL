#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
	
// Functions ending with O -> Optional; faiures exit with error message and NULL
// Functions ending with M -> Mandatory failures exit with error message and error code = terminating program


enum ERROR_ENUMS {
	FAILED_TO_INIT_GLFW = 1,
	FAILED_TO_CREATE_WINDOW = 2,
	FAILED_TO_INITIALIZE_GLAD = 3,
	FAILED_TO_GET_PRIMARY_MONITOR = 4,
};

enum WINDOW_MODES {
	WINDOWED = 0,
	FULL_SCREEN = 1,
	BORDERLESS_WINDOWED = 2,
};

GLFWmonitor* GLFW_Get_Primary_Monitor_O() {
	GLFWmonitor* monitor = glfwGetPrimaryMonitor();
	if (!monitor) { std::cerr << "Failed to get primary monitor\n"; return NULL; }
	return monitor;
}

GLFWmonitor* GLFW_Get_Primary_Monitor_M() {
	GLFWmonitor* monitor = glfwGetPrimaryMonitor();
	if (!monitor) { std::cerr << "Failed to get primary monitor\n"; exit(FAILED_TO_GET_PRIMARY_MONITOR); }
	return monitor;
}

void Framebuffer_Size_Callback(GLFWwindow* window, const int width, const int height) {
	glViewport(0, 0, width, height);
}

void Set_Screen_Mode(GLFWwindow* window, const WINDOW_MODES window_mode) {
	if (window_mode == WINDOW_MODES::FULL_SCREEN) {
		GLFWmonitor* monitor = GLFW_Get_Primary_Monitor_O();

		if (!monitor) {
			std::cerr << "Failed to set full screen mode: could not get primary monitor\n";
			glfwSetWindowMonitor(window, NULL, 0, 0, 800, 600, GLFW_DONT_CARE);
			return;
		}
		const GLFWvidmode* mode = glfwGetVideoMode(monitor);
		glfwSetWindowMonitor(window, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
	}
}

void Monitor_Connection_Changed(GLFWmonitor* monitor, int event) {
	if (event == GLFW_CONNECTED) {

	}
	else if (event == GLFW_DISCONNECTED) {

	}

	//GLFWmonitor* monitor = glfwGetPrimaryMonitor();
	//glfwSetWindowMonitor(window, monitor, 0, 0, 800, 600, GLFW_DONT_CARE);
}

GLFWwindow* Set_Up() {
	if (!glfwInit()) {
		std::cerr << "Failed to initialize GLFW\n";
		exit(FAILED_TO_INIT_GLFW);
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_FOCUSED, GLFW_TRUE);

	GLFWwindow* window = glfwCreateWindow(800, 600, "Title", NULL, NULL);
	if (window == NULL) {
		std::cerr << "Failed to create GLFW window\n";
		glfwTerminate();
		exit(FAILED_TO_CREATE_WINDOW);
	}

	glfwMakeContextCurrent(window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cerr << "Failed to initialize GLAD\n";
		glfwTerminate();
		exit(FAILED_TO_INITIALIZE_GLAD);
	}

	int monitor_xpos, monitor_ypos, monitor_width, monitor_height;
	glfwGetMonitorWorkarea(GLFW_Get_Primary_Monitor_O(), &monitor_xpos, &monitor_ypos, &monitor_width, &monitor_height);

	glViewport(monitor_xpos, monitor_ypos, 800, 600);

	glfwSetFramebufferSizeCallback(window, Framebuffer_Size_Callback);
	glfwSetMonitorCallback(Monitor_Connection_Changed);

	//glfwSetWindowMonitor(window, GLFW_Get_Primary_Monitor(), 0, 0, 1920, 1080, GLFW_DONT_CARE);
	return window;
}

void Process_Input(GLFWwindow* window) {
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, true);
	}
}



int main() {
	GLFWwindow* window = Set_Up();

	while (!glfwWindowShouldClose(window)) {
		Process_Input(window);

		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		glfwPollEvents();
		glfwSwapBuffers(window);
	}

	glfwTerminate();
	return 0;
}




