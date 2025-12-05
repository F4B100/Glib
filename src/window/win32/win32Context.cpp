//
// Created by Fabio on 25/11/2025.
//

#ifdef _WIN32
#include <iostream>
#include <string>

#include "win32.h"

bool Glib::Win32Context::started = false;
HINSTANCE Glib::Win32Context::instance = nullptr;
std::wstring *Glib::Win32Context::windowClassName = nullptr;
std::wstring *Glib::Win32Context::windowMenuName = nullptr;
std::thread *Glib::Win32Context::windowThread = nullptr;
std::mutex Glib::Win32Context::windowCreateMutex = std::mutex();
std::vector<Glib::win32WindowCreateInfo> Glib::Win32Context::windowCreate = std::vector<win32WindowCreateInfo>();
std::mutex Glib::Win32Context::windowEventsMutex = std::mutex();
std::vector<Glib::windowEvent> Glib::Win32Context::windowEvents = std::vector<windowEvent>();

void Glib::Win32Context::windowEventHandler() {
	while (true) {
		MSG msg;
		while(PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}

		windowCreateMutex.lock();
		if (windowCreate.size() > 0) {
			for (win32WindowCreateInfo createInfo: windowCreate) {
				startNewWindowInThread(&createInfo);
			}
			windowCreate.resize(0);
		}
		windowCreateMutex.unlock();
	}
}

void Glib::Win32Context::startWin32Context() {
	if (!started) {
		instance = GetModuleHandle(nullptr);
		started = true;

		windowClassName = new std::wstring(L"GlibWindowClass");
		windowMenuName = new std::wstring(L"GlibMenuName");

		WNDCLASSEX wc = {};
		wc.cbSize = sizeof(wc);
		wc.hInstance = instance;
		wc.lpfnWndProc = GlibWProc;
		wc.lpszMenuName = windowMenuName->c_str();
		wc.lpszClassName = windowClassName->c_str();
		wc.hCursor = LoadCursor(instance, IDC_ARROW);
		wc.hbrBackground = reinterpret_cast<HBRUSH>((COLOR_WINDOW + 1));
		RegisterClassEx(&wc);

		SetProcessDPIAware();

		windowThread = new std::thread(windowEventHandler);
	}
}

HINSTANCE Glib::Win32Context::getHinstance() {
	return instance;
}

std::wstring* Glib::Win32Context::getClassName() {
	return windowClassName;
}

std::wstring* Glib::Win32Context::getMenuName() {
	return windowMenuName;
}

double Glib::Win32Context::win32GetTime() {
	LARGE_INTEGER frequency;
	LARGE_INTEGER counter;

	QueryPerformanceFrequency(&frequency);
	QueryPerformanceCounter(&counter);

	return static_cast<double>(counter.QuadPart) / static_cast<double>(frequency.QuadPart);
}

void Glib::Win32Context::createNewWindow(win32WindowCreateInfo *info) {
	windowCreateMutex.lock();
	win32WindowCreateInfo createInfo = {
		.windowInfo = info->windowInfo,
		.window = info->window
	};
	windowCreate.push_back(createInfo);
	windowCreateMutex.unlock();
}

void Glib::Win32Context::startNewWindowInThread(win32WindowCreateInfo *info) {
	Win32Window *window = info->window;
	windowCreateInfo *windowCreateInfo = info->windowInfo;

	std::wstring windowNameWide(L"");

	windowNameWide.resize(windowCreateInfo->windowName.size() + 1);

	for (int i = 0;i < windowCreateInfo->windowName.size();i++) {
		char c = windowCreateInfo->windowName.at(i);
		windowNameWide.at(i) = static_cast<wchar_t>(c);
	}
	windowNameWide.at(windowCreateInfo->windowName.size()) = L'\0';

	window->windowHandle = CreateWindowEx(
		0,
		getClassName()->c_str(),
		windowNameWide.c_str(),
		WS_OVERLAPPEDWINDOW,

		windowCreateInfo->x, windowCreateInfo->y,
		windowCreateInfo->width, windowCreateInfo->heigth,

		nullptr,
		nullptr,
		Win32Context::getHinstance(),
		window
	);

	if (window->windowHandle == nullptr) {
		MessageBox(nullptr, L"Window Creation Failed", L"Error", 0);
	}

	ShowWindow(window->windowHandle, 10);
}

LRESULT Glib::Win32Context::GlibWProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	Win32Window *window;

	if (uMsg == WM_NCCREATE) {
		CREATESTRUCT* cs = reinterpret_cast<CREATESTRUCT *>(lParam);
		window = static_cast<Win32Window *>(cs->lpCreateParams);
		SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(window));
	} else {
		window = reinterpret_cast<Win32Window *>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
	}

	if (window == nullptr) {
		return DefWindowProc(hwnd, uMsg, wParam, lParam);
	}

	windowEvent event = {};
	switch (uMsg) {
		case WM_MOUSEMOVE:
			event.window = window;
			event.eventCode = EVENT_MOUSE_MOVE;
			event.eventData.mouseMove.posX = GET_X_LPARAM(lParam);
			event.eventData.mouseMove.posY = GET_Y_LPARAM(lParam);
			windowEventsMutex.lock();
			windowEvents.push_back(event);
			windowEventsMutex.unlock();
			break;
		case WM_CLOSE:
			DestroyWindow(hwnd);
			window->windowState = WINDOW_CLOSED;
			break;
		case WM_DESTROY:
			break;
		default:
			return DefWindowProc(hwnd, uMsg, wParam, lParam);
	}
	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

void Glib::Win32Context::processWin32Events() {
	windowEventsMutex.lock();
	for (windowEvent event: windowEvents) {
		switch (event.eventCode) {
			case EVENT_MOUSE_MOVE:
				if (!event.window->eventMouseMove) {
					break;
				}
				event.window->eventMouseMove(&event.eventData);
			case EVENT_MOUSE_DOWN:
				if (!event.window->eventMouseDown) {
					break;
				}
				event.window->eventMouseDown(&event.eventData);
			case EVENT_MOUSE_UP:
				if (!event.window->eventMouseUp) {
					break;
				}
				event.window->eventMouseUp(&event.eventData);
			default:
				break;
		}
		windowEvents.resize(0);
	}
	windowEventsMutex.unlock();
}

void Glib::Window::processWindowEvents() {
	Win32Context::processWin32Events();
}

#endif
