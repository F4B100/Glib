//
// Created by Fabio on 25/11/2025.
//

#include "src/window/window.h"

void eventMouseMove(Glib::eventData *event) {
	printf("%d|%d\n", event->mouseMove.posX, event->mouseMove.posY);
}

int main(int argc, char* argv[]) {
	Glib::windowCreateInfo createInfo = {};
	createInfo.windowName = "YES";
	createInfo.width = 1200;
	createInfo.heigth = 1200;
	createInfo.x = 1000;
	createInfo.y = 0;

	Glib::Window* window = Glib::Window::createWindow(&createInfo);
	Glib::Window* window2 = Glib::Window::createWindow(&createInfo);

	window->setCallback(Glib::EVENT_MOUSE_MOVE, eventMouseMove);
	window2->setCallback(Glib::EVENT_MOUSE_MOVE, eventMouseMove);

	while (!window->isClosed()) {
		Glib::Window::processWindowEvents();
	}

	delete window;
}
