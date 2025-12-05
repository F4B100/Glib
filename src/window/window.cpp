//
// Created by Fabio on 27/11/2025.
//

#include "window.h"

void Glib::Window::setCallback(eventCodes callbackCode, void(*func)(eventData *)) {
	switch (callbackCode) {
		case EVENT_MOUSE_DOWN:
			this->eventMutex.lock();
			this->eventMouseDown = func;
			this->eventMutex.unlock();
			break;
		case EVENT_MOUSE_UP:
			this->eventMutex.lock();
			this->eventMouseUp = func;
			this->eventMutex.unlock();
			break;
		case EVENT_MOUSE_MOVE:
			this->eventMutex.lock();
			this->eventMouseMove = func;
			this->eventMutex.unlock();
			break;
		default:
			break;
	}
}
