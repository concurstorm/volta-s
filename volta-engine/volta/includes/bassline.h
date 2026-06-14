#pragma once



#ifdef DLL_EXPORT
#define BASS_API __declspec(dllexport)
#else
#define BASS_API __declspec(dllimport)
#endif
