#include "first_app.h"

namespace lve 
{
	void FirstApp::run()
	{
		while (!lveWindow.shouldClose()) {

			//Poll window events while this is active.
			glfwPollEvents();
		}
	}

}



