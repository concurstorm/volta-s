#pragma once
#include "core.h"
#include <iostream>
#include <spdlog/logger.h>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>

namespace Core {


class CORE_API Logger {

public:
	static void Init();

	static std::shared_ptr<spdlog::logger>& GetCoreLogger() { return s_CoreLogger; }
	static std::shared_ptr<spdlog::logger>& GetClientLogger() { return s_ClientLogger; }

private:
	static std::shared_ptr<spdlog::logger> s_CoreLogger;
	static std::shared_ptr<spdlog::logger> s_ClientLogger;
	
};


#define VE_CORE_ERROR(...)				::Core::Logger::GetCoreLogger()->error(__VA_ARGS__)
#define VE_CORE_WARN(...)				::Core::Logger::GetCoreLogger()->warn(__VA_ARGS__)
#define VE_CORE_INFO(...)				::Core::Logger::GetCoreLogger()->info(__VA_ARGS__)
#define VE_CORE_TRACE(...)				::Core::Logger::GetCoreLogger()->trace(__VA_ARGS__)
#define VE_CORE_FATAL(...)				::Core::Logger::GetCoreLogger()->fatal(__VA_ARGS__)

#define VE_ERROR(...)					::Core::Logger::GetClientLogger()->error(__VA_ARGS__)
#define VE_WARN(...)					::Core::Logger::GetClientLogger()->warn(__VA_ARGS__)
#define VE_INFO(...)					::Core::Logger::GetClientLogger()->info(__VA_ARGS__)
#define VE_TRACE(...)					::Core::Logger::GetClientLogger()->trace(__VA_ARGS__)
#define VE_FATAL(...)					::Core::Logger::GetClientLogger()->fatal(__VA_ARGS__)
}

