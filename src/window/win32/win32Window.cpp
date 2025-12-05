//
// Created by Fabio on 25/11/2025.
//

#ifdef _WIN32

#include "win32.h"

Glib::Win32Window::Win32Window(pWindowCreateInfo windowCreateInfo) {
	Win32Context::startWin32Context();

	this->windowStartTime = Win32Context::win32GetTime();

	win32WindowCreateInfo info = {};
	info.window = this;
	info.windowInfo = windowCreateInfo;

	Win32Context::createNewWindow(&info);
}

Glib::Win32Window::~Win32Window() {

}

void Glib::Win32Window::setSize(int32_t x, int32_t y) {

}

void Glib::Win32Window::getSize(int32_t *x, int32_t *y) {

}

void Glib::Win32Window::setPos(int32_t x, int32_t y) {

}

void Glib::Win32Window::getPos(int32_t *x, int32_t *y) {

}

double Glib::Win32Window::getTimeSinceCreated() {
	return Win32Context::win32GetTime() - this->windowStartTime;
}

bool Glib::Win32Window::isClosed() {
	return (windowState & WINDOW_CLOSED) == WINDOW_CLOSED;
}

Glib::Window* Glib::Window::createWindow(pWindowCreateInfo windowCreateInfo) {
	return new Win32Window(windowCreateInfo);
}


#endif
