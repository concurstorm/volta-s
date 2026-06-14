-- premake5.lua

workspace "volta-engine"

configurations {"Debug", "Development", "Release"}
startproject "sandbox"

    location "%{wks.name}"
    filename "%{wks.name}"
    platforms {"Win32", "Win64", "x64"}
    architecture "x64"

-- Bassline Library

project "volta"

location "%{wks.name}/%{prj.name}"
filename "%{prj.name}"

    kind "SharedLib"
    language "C++"
    targetdir "%{wks.name}/%{prj.name}/bin/%{cfg.platform}_%{cfg.buildcfg}"
    objdir "%{wks.name}/%{prj.name}/bin-int/%{cfg.platform}_%{cfg.buildcfg}"
    libdirs {
        "%{wks.name}/core/bin/%{cfg.platform}_%{cfg.buildcfg}",
        "%{wks.name}/graphics/bin/%{cfg.platform}_%{cfg.buildcfg}"
    }
    

    includedirs {
            "%{wks.name}/volta/includes",
            "%{wks.name}/core/includes", 
            "%{wks.name}/graphics/includes/",
            "%{wks.name}/physics/includes",
            "%{wks.name}/math/includes",
            }

    files {"%{wks.name}/%{prj.name}/includes/**.h", "%{wks.name}/%{prj.name}/src/**.cpp"}
    defines {"DLL_EXPORT"}


    filter "configurations:Debug"
        defines {"DEBUG"}
        symbols "On"

    filter "configurations:Development"
        defines {"DEBUG"}
        symbols "On"

    filter "configurations:Release"
        defines {"NDEBUG"}
        optimize "On"


-- Graphics Library

project "graphics"

    location "%{wks.name}/%{prj.name}"
    filename "%{prj.name}"

    kind "SharedLib"
    language "C++"
    targetdir "%{wks.name}/%{prj.name}/bin/%{cfg.platform}_%{cfg.buildcfg}"
    objdir "%{wks.name}/%{prj.name}/bin-int/%{cfg.platform}_%{cfg.buildcfg}"
    libdirs {
        "%{wks.name}/volta/bin/%{cfg.platform}_%{cfg.buildcfg}",
        "%{wks.name}/core/bin/%{cfg.platform}_%{cfg.buildcfg}",
    }
    includedirs {
            "%{wks.name}/core/includes", 
            "%{wks.name}/volta/includes",
            "%{wks.name}/graphics/includes",
            "%{wks.name}/physics/includes",
            "%{wks.name}/math/includes",
            }

links {"volta","core", "opengl32", "kernel32"}

    files {"%{wks.name}/%{prj.name}/includes/**.h", "%{wks.name}/%{prj.name}/src/**.cpp"}
    
    defines {"DLL_EXPORT"}

    filter "configurations:Debug"
        defines {"DEBUG"}
        symbols "On"

    filter "configurations:Development"
        defines {"DEBUG"}
        symbols "On"

    filter "configurations:Release"
        defines {"NDEBUG"}
        optimize "On"

-- Core Library

project "core"

    location "%{wks.name}/%{prj.name}"

    kind "SharedLib"
    language "C++"
    targetdir "%{wks.name}/%{prj.name}/bin/%{cfg.platform}_%{cfg.buildcfg}"
    objdir "%{wks.name}/%{prj.name}/bin-int/%{cfg.platform}_%{cfg.buildcfg}"

    libdirs {
        "%{wks.name}/volta/bin/%{cfg.platform}_%{cfg.buildcfg}",
    }

    includedirs {
            "%{wks.name}/core/includes", 
            "%{wks.name}/volta/includes",
            "%{wks.name}/graphics/includes",
            "%{wks.name}/physics/includes",
            "%{wks.name}/math/includes",
            }

links {"volta"}

     files {"%{wks.name}/%{prj.name}/includes/**.h", "%{wks.name}/%{prj.name}/src/**.cpp"}
     defines {"DLL_EXPORT"}

    filter "configurations:Debug"
        defines {"DEBUG"}
        symbols "On"

    filter "configurations:Development"
        defines {"DEBUG"}
        symbols "On"

    filter "configurations:Release"
        defines {"NDEBUG"}
        optimize "On"

-- Math Library

project "math"

    location "%{wks.name}/%{prj.name}"

    kind "StaticLib"
    language "C++"
    targetdir "bin/%{cfg.buildcfg}"
    objdir "%{wks.name}/%{prj.name}/bin-int/%{cfg.platform}_%{cfg.buildcfg}"
    includedirs {
             "%{wks.name}/core/includes", 
             "%{wks.name}/volta/includes",
             "%{wks.name}/graphics/includes",
             "%{wks.name}/physics/includes",
             "%{wks.name}/math/includes",
             }

    files {"%{wks.name}/%{prj.name}/includes/**.h", "%{wks.name}/%{prj.name}/src/**.cpp"}

    filter "configurations:Debug"
        defines {"DEBUG"}
        symbols "On"

    filter "configurations:Development"
        defines {"DEBUG"}
        symbols "On"

    filter "configurations:Release"
        defines {"NDEBUG"}
        optimize "On"

-- Physics Library

project "physics"

    location "%{wks.name}/%{prj.name}"

    kind "SharedLib"
    language "C++"
    targetdir "%{wks.name}/%{prj.name}/bin/%{cfg.platform}_%{cfg.buildcfg}"
    objdir "%{wks.name}/%{prj.name}/bin-int/%{cfg.platform}_%{cfg.buildcfg}"

    files {"%{wks.name}/%{prj.name}/includes/**.h", "%{wks.name}/%{prj.name}/src/**.cpp"}

    filter "configurations:Debug"
        defines {"DEBUG"}
        symbols "On"

    filter "configurations:Development"
        defines {"DEBUG"}
        symbols "On"

    filter "configurations:Release"
        defines {"NDEBUG"}
        optimize "On"


        -- Editor

project "editor"

    location "%{wks.name}/%{prj.name}"
    kind "WindowedApp"
    language "C++"

    targetdir "%{wks.name}/%{prj.name}/bin/%{cfg.platform}_%{cfg.buildcfg}"
    objdir "%{wks.name}/%{prj.name}/bin-int/%{cfg.platform}_%{cfg.buildcfg}"
    libdirs {
        "%{wks.name}/volta/bin/%{cfg.platform}_%{cfg.buildcfg}",
        "%{wks.name}/core/bin/%{cfg.platform}_%{cfg.buildcfg}",
        "%{wks.name}/graphics/bin/%{cfg.platform}_%{cfg.buildcfg}"
    }

    includedirs {
             "%{wks.name}/core/includes", 
             "%{wks.name}/volta/includes",
             "%{wks.name}/graphics/includes",
             "%{wks.name}/physics/includes",
             "%{wks.name}/math/includes",
             }

    links {"volta", "core", "graphics", "opengl32", "kernel32"}

    files {"%{wks.name}/%{prj.name}/includes/**.h", "%{wks.name}/%{prj.name}/src/**.cpp"}

    filter "configurations:Debug"
        defines {"DEBUG"}
        symbols "On"
        
    filter "configurations:Development"
        defines {"DEBUG"}
        symbols "On"

    filter "configurations:Release"
        defines {"NDEBUG"}
        optimize "On"

-- Sandbox

project "sandbox"

    location "%{wks.name}/%{prj.name}"
    kind "WindowedApp"
    language "C++"

    targetdir "%{wks.name}/%{prj.name}/bin/%{cfg.platform}_%{cfg.buildcfg}"
    objdir "%{wks.name}/%{prj.name}/bin-int/%{cfg.platform}_%{cfg.buildcfg}"
    libdirs {
        "%{wks.name}/volta/bin/%{cfg.platform}_%{cfg.buildcfg}",
        "%{wks.name}/core/bin/%{cfg.platform}_%{cfg.buildcfg}",
        "%{wks.name}/graphics/bin/%{cfg.platform}_%{cfg.buildcfg}"
    }

    includedirs {
             "%{wks.name}/core/includes", 
             "%{wks.name}/volta/includes",
             "%{wks.name}/graphics/includes",
             "%{wks.name}/physics/includes",
             "%{wks.name}/math/includes",
             }

    links {"volta", "core", "graphics", "opengl32", "kernel32"}

    files {"%{wks.name}/%{prj.name}/includes/**.h", "%{wks.name}/%{prj.name}/src/**.cpp"}

    filter "configurations:Debug"
        defines {"DEBUG"}
        symbols "On"
        
    filter "configurations:Development"
        defines {"DEBUG"}
        symbols "On"

    filter "configurations:Release"
        defines {"NDEBUG"}
        optimize "On"