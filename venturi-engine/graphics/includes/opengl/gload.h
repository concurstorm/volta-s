#pragma once

#include "platform.h"
#include "opengl.h"
#include "graphics.h"
//NOTE THEN DELETE: These PFN are functions that we dont call directly like a regular function call. We use pointers to look up their location 
// Then we call
//wglGetProcAddress first to find it in memory then 

extern GRAPHICS_API bool LoadOpenGLExtensions(void);
//NOTE: I didnt put GRAPHICS_API which gave me an LNK2001 error since the remaining issue was the exe importing these symbols.
extern "C" {
	/* WGL_ARB_extensions_string */
	extern GRAPHICS_API PFNWGLGETEXTENSIONSSTRINGARBPROC wglGetExtensionsStringARB;
	/* WGL_ARB_pixel_format */
	extern GRAPHICS_API PFNWGLCHOOSEPIXELFORMATARBPROC wglChoosePixelFormatARB;

	extern GRAPHICS_API PFNWGLCREATECONTEXTATTRIBSARBPROC wglCreateContextAttribsARB;
		   
	extern GRAPHICS_API PFNWGLMAKECONTEXTCURRENTARBPROC wglMakeContextCurrentARB;
		  
	extern GRAPHICS_API PFNWGLGETPIXELFORMATATTRIBIVARBPROC wglGetPixelFormatAttribivARB;
		   
	extern GRAPHICS_API PFNWGLGETPIXELFORMATATTRIBFVARBPROC wglGetPixelFormatAttribfvARB;
		   
	extern GRAPHICS_API PFNWGLGETCURRENTREADDCARBPROC wglGetCurrentReadDCARB;
		   
	extern GRAPHICS_API PFNGLBINDBUFFERPROC glBindBuffer;
		   
	extern GRAPHICS_API PFNGLBINDFRAMEBUFFERPROC glBindFramebuffer;
		   
	extern GRAPHICS_API PFNGLGENBUFFERSPROC glGenBuffers;
		   
	extern GRAPHICS_API PFNGLBINDVERTEXARRAYPROC glBindVertexArray;
		   
	extern GRAPHICS_API PFNGLBINDVERTEXBUFFERPROC glBindVertexBuffer;
		   
	extern GRAPHICS_API PFNGLGENVERTEXARRAYSPROC glGenVertexArrays; 
		   
	extern GRAPHICS_API PFNGLGENFRAMEBUFFERSPROC glGenFramebuffers;
		   
	extern GRAPHICS_API PFNGLENABLEVERTEXATTRIBARRAYPROC glEnableVertexAttribArray;
		   
	extern GRAPHICS_API PFNGLDISABLEVERTEXATTRIBARRAYPROC glDisableVertexAttribArray;
		   
	extern GRAPHICS_API PFNGLBUFFERSTORAGEPROC glBufferStorage;
		   
	extern GRAPHICS_API PFNGLBUFFERDATAPROC glBufferData;
		   
	extern GRAPHICS_API PFNGLNAMEDBUFFERSTORAGEPROC glNamedBufferStorage;
		   
	extern GRAPHICS_API PFNGLNAMEDBUFFERDATAPROC glNamedBufferData;
		   
	extern GRAPHICS_API PFNGLCREATEBUFFERSPROC glCreateBuffers;

	extern GRAPHICS_API PFNGLVERTEXATTRIBPOINTERPROC glVertexAttribPointer;

	extern GRAPHICS_API PFNGLCREATEPROGRAMPROC glCreateProgram;

	extern GRAPHICS_API PFNGLCREATESHADERPROC glCreateShader;

	extern GRAPHICS_API PFNGLATTACHSHADERPROC glAttachShader;

	extern GRAPHICS_API PFNGLSHADERSOURCEPROC glShaderSource;

	extern GRAPHICS_API PFNGLGETSHADERIVPROC glGetShaderiv;

	extern GRAPHICS_API PFNGLCOMPILESHADERPROC glCompileShader;

	extern GRAPHICS_API PFNGLLINKPROGRAMPROC glLinkProgram;

	extern GRAPHICS_API PFNGLUSEPROGRAMPROC glUseProgram;

	extern GRAPHICS_API PFNGLGETPROGRAMINFOLOGPROC glGetProgramInfoLog;
}

