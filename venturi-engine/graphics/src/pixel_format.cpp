#include "Windows.h"
#include "platform.h"
#include "opengl/pixel_format.h"


const int QueryIntAttributes(const int integerAttributeList[], int queryResults[], int numElements) {
	int i = 0;
	int j = 0;
	
	for (int i = 0; i <= numElements; i++) {
		queryResults[j] = integerAttributeList[i];
		i++;
		j++;
	}
	return queryResults[j];
}

const FLOAT QueryFloatAttributes(const FLOAT floatAttributeList[], FLOAT floatQueryResults[], int numElements) {
	int i = 0;
	int j = 0;

	for (int i = 0; i <= numElements; i++) {
		floatQueryResults[j] = floatAttributeList[i];
		i++;
		j++;
	}
	return floatQueryResults[j];
}

const FLOAT ConvertIntToFloatList(const int integerAttributeList[], FLOAT floatAttributeList[], int numElements) {

	int i = 0;
	int j = 0;

	for (int i = 0; i < numElements; i++) {
		floatAttributeList[j] = static_cast<FLOAT>(integerAttributeList[i]);
		j++;
	}

	return floatAttributeList[j];
}