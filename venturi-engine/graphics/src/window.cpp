#include <windows.h>
#include "assertions.h"
#include "debugger.h"
#include "window.h"
#include "opengl/opengl.h"
#include "platform.h"
#include "opengl/pixel_format.h"
#include "core.h"


void RegisterWindow(HINSTANCE hInstance, int nCmdShow) {

	HINSTANCE handleToInstance = hInstance;
	const wchar_t FAKE_CLASS_NAME[] = L"Domain"; 

	WNDCLASSW fakeWindowClass = { };

	fakeWindowClass.style = CS_OWNDC;
	fakeWindowClass.lpfnWndProc = fakeWindowProcedure;
	fakeWindowClass.lpszClassName = L"Sandbox";
	fakeWindowClass.hInstance = handleToInstance;

	RegisterClassW(&fakeWindowClass);

	HWND fakeHandleToWindow = CreateWindowW(fakeWindowClass.lpszClassName,
		L"Sandbox",
		WS_OVERLAPPEDWINDOW | WS_VISIBLE,
		0, 0, 640, 480, 0, 0, handleToInstance, 0);

	UnregisterClassW(fakeWindowClass.lpszClassName, handleToInstance);  

	
	ASSERT(fakeHandleToWindow == NULL);

	const wchar_t CLASS_NAME[] = L"Sandbox";

	WNDCLASSW windowClass = { };

	windowClass.style = CS_OWNDC;
	windowClass.lpfnWndProc = WindowProcedure;
	windowClass.lpszClassName = L"Sandbox";
	windowClass.hInstance = handleToInstance;

	RegisterClassW(&windowClass);

	ASSERT(!RegisterClassW(&windowClass));
	

	HWND handleToWindow = CreateWindowW(windowClass.lpszClassName,
		L"Sandbox",
		WS_OVERLAPPEDWINDOW | WS_VISIBLE,
		0, 0, 1080, 720, 0, 0, handleToInstance, 0);

	ASSERT(!handleToWindow == NULL);

	ShowWindow(handleToWindow, nCmdShow);

	PrintToDebug(L"Welcome To Volta Engine!\n");
	
	PrintToDebug(L"\n");

	PrintToDebug(L"========================================\n");

	PrintToDebug(L"\n");

	PrintToDebug(L"Console Initialized Successfully!\n");

	PrintToDebug(L" \n");
}

LRESULT CALLBACK fakeWindowProcedure(HWND fakeHandleToWindow, UINT message, WPARAM wParam, LPARAM lParam) {

	switch (message) {

	case WM_CREATE:
	{
		//List properties for the OpenGL default frame buffer with PIXELFORMATDESCRIPTOR.
		PIXELFORMATDESCRIPTOR pixelFormatDescriptor = {

			sizeof(PIXELFORMATDESCRIPTOR),
			1,																							//Version
			PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER, LPD_TYPE_RGBA,
			32,
			0, 0, 0, 0, 0, 0,
			0,
			0,
			0,
			0, 0, 0, 0,
			24,
			8,
			0,
			PFD_MAIN_PLANE,
			0,
			0, 0, 0
		};

		HDC fakeDContext = GetDC(fakeHandleToWindow);
		int choosePixelFormat; //Stores chosen pixel format to set the pixel format.
		choosePixelFormat = ChoosePixelFormat(fakeDContext, &pixelFormatDescriptor);

		SetPixelFormat(fakeDContext, choosePixelFormat, &pixelFormatDescriptor);

		HGLRC fakeGLRenderingContext = wglCreateContext(fakeDContext);

		wglMakeCurrent(fakeDContext, fakeGLRenderingContext);

		LoadOpenGLExtensions();

		PrintToDebug(L"WGL Extensions Loaded Successfully! \n");
		PrintToDebug(L" \n");

		//NOTE:Dont destroy the context because that context must be current still in order be referred to.

		DestroyWindow(fakeHandleToWindow);
		
	}
	break;

	return DefWindowProc(fakeHandleToWindow, message, wParam, lParam);
	}
}


LRESULT CALLBACK WindowProcedure(HWND handleToWindow, UINT message, WPARAM wParam, LPARAM lParam) {

	switch (message) {

	case WM_CREATE:
	{

		// CreateContext(handleToWindow);

		HDC handleDrawContext = GetDC(handleToWindow);
		HDC handleReadDContext = wglGetCurrentReadDCARB();
		//Each entry of this integer list = (Attribute, Value)
		//0 marks the end of the list
		const int integerAttributeList[] = {
		WGL_DRAW_TO_WINDOW_ARB, GL_TRUE, //displayable object
		WGL_SUPPORT_OPENGL_ARB, GL_TRUE,
		WGL_DOUBLE_BUFFER_ARB, GL_TRUE,
		WGL_PIXEL_TYPE_ARB, WGL_TYPE_RGBA_ARB,
		WGL_COLOR_BITS_ARB, 32,
		WGL_DEPTH_BITS_ARB, 24,
		WGL_STENCIL_BITS_ARB, 8,
		0
		};

		const int numElements = (sizeof(integerAttributeList) / 4);


		int pixelFormat = 1;
		int numAttributes = ((numElements - 1) / 2) + 1;
		UINT numFormats;

		const int NUM_ELEMENTS = numElements;
		const int NUM_ATTRIBUTES = ((numElements - 1) / 2) + 1;
		const int QUERY_RESULTS = NUM_ATTRIBUTES - 1; //offsets the 0 attribute from the resulting values.

		int queryResults[QUERY_RESULTS] = { };
		int attributes[NUM_ATTRIBUTES] = { }; //Stores pixelAttributeQuery results
		FLOAT floatQueryResults[QUERY_RESULTS] = { };
		FLOAT floatAttributeList[NUM_ELEMENTS] = { };
		FLOAT floatAttributes[NUM_ATTRIBUTES] = { };

		ASSERT(wglGetExtensionsStringARB(handleDrawContext)); //log this since it returns a string.

		PrintToDebug(L"Extension Strings Retrieved Successfully! \n");
		PrintToDebug(L" \n");


		BOOL isPixelFormatValid;

		ConvertIntToFloatList(integerAttributeList, floatAttributeList, numElements);

		isPixelFormatValid = wglChoosePixelFormatARB(handleDrawContext, integerAttributeList, floatAttributeList, pixelFormat, &pixelFormat, &numFormats);

		ASSERT(isPixelFormatValid == TRUE);

		QueryIntAttributes(integerAttributeList, attributes, numElements);
		QueryFloatAttributes(floatAttributeList, floatAttributes, numElements);

		//Main Plane = 0

		isPixelFormatValid = wglGetPixelFormatAttribivARB(handleDrawContext, pixelFormat, 0, QUERY_RESULTS, attributes, queryResults);

		ASSERT(isPixelFormatValid == TRUE);

		isPixelFormatValid = wglGetPixelFormatAttribfvARB(handleDrawContext, pixelFormat, 0, QUERY_RESULTS, attributes, floatQueryResults);

		ASSERT(isPixelFormatValid == TRUE);

		PrintToDebug(L"Pixel format successfully chosen! \n");
		PrintToDebug(L" \n");

		HGLRC openGLRenderingContext = wglCreateContextAttribsARB(handleDrawContext, NULL, integerAttributeList); // Returns handle to OpenG   L rendering context as type HGLRC

		PrintToDebug(L"Context Created. \n");
		PrintToDebug(L" \n");

		ASSERT(wglMakeContextCurrentARB(handleDrawContext, handleReadDContext, openGLRenderingContext));

		PrintToDebug(L"OPENGL CONTEXT ACTIVATED!" L"\n");
		PrintToDebug(L" \n");

	}

	break;

	default:

		ShowWindow(handleToWindow, 1);
		return DefWindowProc(handleToWindow, message, wParam, lParam); //defwindowproc must be within the switch statement for default processing.

	}
}

