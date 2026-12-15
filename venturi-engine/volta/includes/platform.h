#pragma once


#ifdef DLL_EXPORT
#define PLATFORM_API __declspec(dllexport)
#else
#define PLATFORM_API __declspec(dllimport)
#endif




//PLATFORM_API void DetectPlatform();