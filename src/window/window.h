//
// Created by Fabio on 25/11/2025.
//

#ifndef GLIB_WINDOW_H
#define GLIB_WINDOW_H
#pragma once
#include <mutex>
#include <stdint.h>
#include <string>

namespace Glib {
	typedef enum EventCodes {
		EVENT_MOUSE_DOWN,
		EVENT_MOUSE_UP,
		EVENT_MOUSE_MOVE,
	} eventCodes;

	typedef struct EventMouseDown {
		int32_t posX;
		int32_t posY;
		uint8_t buttons;
	} eventMouseDown;

	typedef struct EventMouseUp {
		int32_t posX;
		int32_t posY;
		uint8_t buttons;
	} eventMouseUp;

	typedef struct EventMouseMove {
		int32_t posX;
		int32_t posY;
		int32_t dx;
		int32_t dy;
		bool mouseDown;
	} eventMouseMove;

	typedef union EventData {
		eventMouseDown mouseDown;
		eventMouseUp mouseUp;
		eventMouseMove mouseMove;
	} eventData;

	typedef struct WindowCreateInfo {
		std::string windowName;
		int32_t x, y;
		int32_t width, heigth;
	} windowCreateInfo, *pWindowCreateInfo;

	typedef enum WindowStates {
		WINDOW_OPEN = 0b0,
		WINDOW_FULLSCREEN = 0b1,
		WINDOW_MINIMIZED = 0b10,
		WINDOW_CLOSED = 0b100
	} windowStates;

	class Window {
	private:
		std::mutex eventMutex;
	public:
		void (*eventMouseDown)(eventData *) = nullptr;
		void (*eventMouseUp)(eventData *) = nullptr;
		void (*eventMouseMove)(eventData *) = nullptr;
		windowStates windowState = WINDOW_OPEN;

		virtual ~Window() = default;
		void setCallback(eventCodes callbackCode, void (*func)(eventData*));
		virtual void setSize(int32_t x, int32_t y) = 0;
		virtual void getSize(int32_t *x, int32_t *y) = 0;
		virtual void setPos(int32_t x, int32_t y) = 0;
		virtual void getPos(int32_t *x, int32_t *y) = 0;
		virtual double getTimeSinceCreated() = 0;

		virtual bool isClosed() = 0;

		static Window* createWindow(pWindowCreateInfo windowCreateInfo);
		static void processWindowEvents();
	};

	typedef struct WindowEvent {
		eventCodes eventCode;
		eventData eventData;
		Window *window;
	} windowEvent;
}

#endif //GLIB_WINDOW_H