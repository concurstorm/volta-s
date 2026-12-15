workspace "venturi-engine"
    configurations { "Debug", "Development", "Release" }
    platforms { "x64" }
    architecture "x64"
    startproject "sandbox"
    location "%{wks.name}"
    filename "%{wks.name}"

    filter "configurations:Debug"
        defines { "DEBUG" }
        symbols "On"

    filter "configurations:Development"
        defines { "DEBUG" }
        symbols "On"

    filter "configurations:Release"
        defines { "NDEBUG" }
        optimize "On"

    filter "action:vs*"
        buildoptions {"/utf-8"}
        disablewarnings { "4251", "4715", "4219" }

    filter {} -- Reset filter so project settings apply to all configs

-- Vendors (Header-only / Utility)
project "vendors"
    location "%{wks.name}/%{prj.name}"
    filename "%{prj.name}"
    kind "Utility"
    language "C++"

    files {
        "%{wks.name}/vendors/glfw-3.5.1.bin.WIN64/include/**.h",
        "%{wks.name}/vendors/glm-master/**.hpp",
        "%{wks.name}/vendors/spdlog/include/**.h"
    }

    defines { "_CRT_SECURE_NO_WARNINGS" }

-- Bassline Library (Volta)
project "venturi"
    location "%{wks.name}/%{prj.name}"
    filename "%{prj.name}"
    kind "SharedLib"
    language "C++"

    targetdir ("%{wks.name}/%{prj.name}/bin/%{cfg.platform}_%{cfg.buildcfg}")
    objdir ("%{wks.name}/%{prj.name}/bin-int/%{cfg.platform}_%{cfg.buildcfg}")

    libdirs {
        "%{wks.name}/core/bin/%{cfg.platform}_%{cfg.buildcfg}",
        "%{wks.name}/graphics/bin/%{cfg.platform}_%{cfg.buildcfg}"
    }

    includedirs {
        "%{wks.name}/venturi/includes",
        "%{wks.name}/core/includes",
        "%{wks.name}/graphics/includes",
        "%{wks.name}/physics/includes",
        "%{wks.name}/math/includes",
        "%{wks.location}/vendors/glfw-3.5.1.bin.WIN64/include", -- Added missing comma here
        "%{wks.location}/vendors/spdlog/include"
    }

    files {
        "%{wks.name}/%{prj.name}/includes/**.h",
        "%{wks.name}/%{prj.name}/src/**.cpp"
    }

    defines { "DLL_EXPORT" }

-- Graphics Library
project "graphics"
    location "%{wks.name}/%{prj.name}"
    filename "%{prj.name}"
    kind "SharedLib"
    language "C++"

    targetdir ("%{wks.name}/%{prj.name}/bin/%{cfg.platform}_%{cfg.buildcfg}")
    objdir ("%{wks.name}/%{prj.name}/bin-int/%{cfg.platform}_%{cfg.buildcfg}")

    libdirs {
        "%{wks.name}/volta/bin/%{cfg.platform}_%{cfg.buildcfg}",
        "%{wks.name}/core/bin/%{cfg.platform}_%{cfg.buildcfg}"
    }

    includedirs {
        "%{wks.name}/core/includes",
        "%{wks.name}/venturi/includes",
        "%{wks.name}/graphics/includes",
        "%{wks.name}/physics/includes",
        "%{wks.name}/math/includes",
        "%{wks.location}/vendors/glfw-3.5.1.bin.WIN64/include", -- Added missing comma here
        "%{wks.location}/vendors/spdlog/include"
    }

    links { "venturi", "core", "opengl32", "kernel32" }

    files {
        "%{wks.name}/%{prj.name}/includes/**.h",
        "%{wks.name}/%{prj.name}/src/**.cpp"
    }

    defines { "DLL_EXPORT" }

-- Core Library
project "core"
    location "%{wks.name}/%{prj.name}"
    kind "SharedLib"
    language "C++"

    targetdir ("%{wks.name}/%{prj.name}/bin/%{cfg.platform}_%{cfg.buildcfg}")
    objdir ("%{wks.name}/%{prj.name}/bin-int/%{cfg.platform}_%{cfg.buildcfg}")

    libdirs {
        "%{wks.name}/venturi/bin/%{cfg.platform}_%{cfg.buildcfg}"
    }

    includedirs {
        "%{wks.name}/core/includes",
        "%{wks.name}/venturi/includes",
        "%{wks.name}/graphics/includes",
        "%{wks.name}/physics/includes",
        "%{wks.name}/math/includes",
        "%{wks.location}/vendors/glfw-3.5.1.bin.WIN64/include", -- Added missing comma here
        "%{wks.location}/vendors/spdlog/include"
    }

    links { "venturi" }

    files {
        "%{wks.name}/%{prj.name}/includes/**.h",
        "%{wks.name}/%{prj.name}/src/**.cpp"
    }

    defines { "DLL_EXPORT" }

-- Math Library
project "math"
    location "%{wks.name}/%{prj.name}"
    kind "StaticLib"
    language "C++"

    targetdir ("%{wks.name}/%{prj.name}/bin/%{cfg.platform}_%{cfg.buildcfg}")
    objdir ("%{wks.name}/%{prj.name}/bin-int/%{cfg.platform}_%{cfg.buildcfg}")

    includedirs {
        "%{wks.name}/core/includes",
        "%{wks.name}/venturi/includes",
        "%{wks.name}/graphics/includes",
        "%{wks.name}/physics/includes",
        "%{wks.name}/math/includes"
    }

    files {
        "%{wks.name}/%{prj.name}/includes/**.h",
        "%{wks.name}/%{prj.name}/src/**.cpp"
    }

-- Physics Library
project "physics"
    location "%{wks.name}/%{prj.name}"
    kind "SharedLib"
    language "C++"

    targetdir ("%{wks.name}/%{prj.name}/bin/%{cfg.platform}_%{cfg.buildcfg}")
    objdir ("%{wks.name}/%{prj.name}/bin-int/%{cfg.platform}_%{cfg.buildcfg}")

    files {
        "%{wks.name}/%{prj.name}/includes/**.h",
        "%{wks.name}/%{prj.name}/src/**.cpp"
    }

-- Editor
project "editor"
    location "%{wks.name}/%{prj.name}"
    kind "StaticLib"
    language "C++"

    targetdir ("%{wks.name}/%{prj.name}/bin/%{cfg.platform}_%{cfg.buildcfg}")
    objdir ("%{wks.name}/%{prj.name}/bin-int/%{cfg.platform}_%{cfg.buildcfg}")

    libdirs {
        "%{wks.name}/volta/bin/%{cfg.platform}_%{cfg.buildcfg}",
        "%{wks.name}/core/bin/%{cfg.platform}_%{cfg.buildcfg}",
        "%{wks.name}/graphics/bin/%{cfg.platform}_%{cfg.buildcfg}"
    }

    includedirs {
        "%{wks.name}/core/includes",
        "%{wks.name}/venturi/includes",
        "%{wks.name}/graphics/includes",
        "%{wks.name}/physics/includes",
        "%{wks.name}/math/includes"
    }

    links { "venturi", "core", "graphics", "opengl32", "kernel32" }

    files {
        "%{wks.name}/%{prj.name}/includes/**.h",
        "%{wks.name}/%{prj.name}/src/**.cpp"
    }

-- Sandbox
project "sandbox"
    location "%{wks.name}/%{prj.name}"
    kind "WindowedApp"
    language "C++"

    targetdir ("%{wks.name}/%{prj.name}/bin/%{cfg.platform}_%{cfg.buildcfg}")
    objdir ("%{wks.name}/%{prj.name}/bin-int/%{cfg.platform}_%{cfg.buildcfg}")

    libdirs {
        "%{wks.name}/venturi/bin/%{cfg.platform}_%{cfg.buildcfg}",
        "%{wks.name}/core/bin/%{cfg.platform}_%{cfg.buildcfg}",
        "%{wks.name}/graphics/bin/%{cfg.platform}_%{cfg.buildcfg}",
        "%{wks.location}/vendors/glfw-3.5.1.bin.WIN64/lib-vc2026"
    }

    includedirs {
        "%{wks.name}/core/includes",
        "%{wks.name}/venturi/includes",
        "%{wks.name}/graphics/includes",
        "%{wks.name}/physics/includes",
        "%{wks.name}/math/includes",
        "%{wks.location}/vendors/glfw-3.5.1.bin.WIN64/include",
        "%{wks.location}/vendors/spdlog/include"
    }

    links { "venturi", "core", "graphics", "opengl32", "kernel32", "glfw3", "user32", "gdi32"}

    files {
        "%{wks.name}/%{prj.name}/includes/**.h",
        "%{wks.name}/%{prj.name}/src/**.cpp"
    }
