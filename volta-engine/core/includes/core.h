#pragma once

//#include "debugger.h"
// #include "logger.h"


// This file defines the dll import macro to be included into the executable and includes all core public interfaces and utilities.

	#ifdef DLL_EXPORT
		#define CORE_API __declspec(dllexport)
	#else
		#define CORE_API __declspec(dllimport)
	#endif
