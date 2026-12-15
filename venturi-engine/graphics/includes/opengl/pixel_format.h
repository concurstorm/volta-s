#pragma once
#include "platform.h"
#include "opengl.h"

PLATFORM_API const int QueryIntAttributes(const int pixelAttributes[], int queryResults[], int numAttributes);

PLATFORM_API const FLOAT QueryFloatAttributes(const FLOAT floatAttributeList[], FLOAT floatQueryResults[], int numElements);

PLATFORM_API const FLOAT ConvertIntToFloatList(const int integerAttributeList[], FLOAT floatAttributeList[], int numElements);
