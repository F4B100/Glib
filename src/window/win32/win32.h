//
// Created by Fabio on 25/11/2025.
//

#ifndef GLIB_WIN32_H
#define GLIB_WIN32_H
#ifdef _WIN32
#pragma once

#include <mutex>

#include "../window.h"
#define UNICODE
#include <thread>
#include <vector>
#include <windows.h>
#include <windowsx.h>

namespace Glib {
	class Win32Window: public Window
	{
	private:
		double windowStartTime;
	public:
		HWND windowHandle;

		Win32Window(pWindowCreateInfo windowCreateInfo);
		~Win32Window() override;
		void setSize(int32_t x, int32_t y) override;
		void getSize(int32_t *x, int32_t *y) override;
		void setPos(int32_t x, int32_t y) override;
		void getPos(int32_t *x, int32_t *y) override;
		double getTimeSinceCreated() override;

		bool isClosed() override;
	};

	typedef struct Win32WindowCreateInfo {
		windowCreateInfo *windowInfo;
		Win32Window *window;
	} win32WindowCreateInfo;

	class Win32Context {
	private:
		static bool started;
		static HINSTANCE instance;
		static std::wstring *windowClassName;
		static std::wstring *windowMenuName;

		static std::thread *windowThread;
		static std::mutex windowCreateMutex;
		static std::vector<win32WindowCreateInfo> windowCreate;
		static std::mutex windowEventsMutex;
		static std::vector<windowEvent> windowEvents;

		static void windowEventHandler();
	public:
		static void startWin32Context();
		static HINSTANCE getHinstance();
		static std::wstring* getClassName();
		static std::wstring* getMenuName();
		static double win32GetTime();

		static void startNewWindowInThread(win32WindowCreateInfo *info);
		static void createNewWindow(win32WindowCreateInfo *info);
		static LRESULT CALLBACK GlibWProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

		static void processWin32Events();
	};
}

#endif
#endif //GLIB_WIN32_H