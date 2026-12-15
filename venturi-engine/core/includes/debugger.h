#pragma once

#include <Windows.h>
#include <wchar.h>
#include <stdarg.h>
#include <stdio.h>
#include <debugapi.h>
#include "core.h"
#include "bassline.h"


#ifdef DEBUG


extern CORE_API void InitializeConsole();

static HANDLE consoleInputBuffer;
static HANDLE consoleOutputBuffer;




template<typename T>
extern int PrintToDebug(const T* chars) {

	HANDLE consoleOutputBuffer;
	consoleOutputBuffer = CreateFileW(L"CONOUT$", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_WRITE, NULL, OPEN_EXISTING, NULL, NULL);

	UINT numCharsWritten;
	const UINT MAX_CHARS = 1024;
	T buffer[MAX_CHARS] = { }; 

	numCharsWritten = CopyStringToBuffer(chars, buffer);
	//reinterpret_cast<LPCCH>(buffer);
	//MultiByteToWideChar(CP_UTF8, 0, chars, MAX_CHARS, buffer, numCharsWritten);

	WriteConsoleW(consoleOutputBuffer, chars, numCharsWritten, NULL, NULL);

	return numCharsWritten;

}


template<typename T>
extern int CopyStringToBuffer(const T* chars, T buffer[]) {

	UINT NUM_CHARS = 1;

	while (*chars != NULL) {

		T temp = *chars;

		buffer[NUM_CHARS] = temp;
		chars++;
		NUM_CHARS++;
	}

	buffer[NUM_CHARS] = '\0';

	return NUM_CHARS;

}


#endif