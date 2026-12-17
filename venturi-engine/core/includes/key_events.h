#include "logger.h"
#include <GLFW/glfw3.h>


void KeyCallBack(GLFWwindow* window, int key, int scancode, int action, int mods) {

	if (key == GLFW_KEY_SPACE && action == GLFW_PRESS) {
		VE_CORE_INFO("Spacebar pressed!");
	}

}



