#pragma once

#include "external_libraries.h"

#ifdef DLL_EXPORT
#define BASS_API __declspec(dllexport)
#else
#define BASS_API __declspec(dllimport)
#endif
