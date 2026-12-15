#pragma once

#include <windows.h>


#include "platform.h"


extern PLATFORM_API LRESULT CALLBACK fakeWindowProcedure(HWND fakeHandleToWindow, UINT message, WPARAM wParam, LPARAM lParam);
extern PLATFORM_API LRESULT CALLBACK WindowProcedure(HWND handleToWindow, UINT message, WPARAM wParam, LPARAM lParam);

extern PLATFORM_API void RegisterWindow(HINSTANCE hInstance, int cmdShow);