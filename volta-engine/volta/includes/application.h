#pragma once

#include "bassline.h"

class BASS_API Application {

public:

	void CreateApplication();

	void DestroyApplication();

	void Run();

	void End();

private:

	bool m_IsAppRunning;
};