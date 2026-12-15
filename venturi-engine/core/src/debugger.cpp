
#include "core.h"
#include "debugger.h"
#include "GL/GL.h"
#include "graphics.h"


void InitializeConsole() {
	AllocConsole(); 
	
	HANDLE* consoleInputBuffer = new HANDLE;

	*consoleInputBuffer = CreateFileW(L"CONIN$", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING, NULL, NULL); 
	
	SetConsoleCP(CP_UTF8);
	SetConsoleMode(consoleOutputBuffer, ENABLE_VIRTUAL_TERMINAL_PROCESSING);
	SetConsoleMode(consoleInputBuffer, ENABLE_VIRTUAL_TERMINAL_INPUT);

}
