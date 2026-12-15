#include "assertions.h"
#include "platform.h"
#include "core.h"
//#include "logger.h"
#include "opengl/opengl.h"
#include "debugger.h"

//PFNGLVERTEX2HNVPROC for example is a type that makes the variable a pointer an address
//WGL
//Pointer to function definitions get defined before runtime so they can be used normally until LoadOpenGLFunctions is called. MUST NOT GET CALLED BEFORE CALLING LoadOpenGLFunctions which defines the concrete implementations for run-time.
PFNWGLGETEXTENSIONSSTRINGARBPROC wglGetExtensionsStringARB = NULL;

PFNWGLCHOOSEPIXELFORMATARBPROC wglChoosePixelFormatARB = NULL;

PFNWGLCREATECONTEXTATTRIBSARBPROC wglCreateContextAttribsARB = NULL;

PFNWGLMAKECONTEXTCURRENTARBPROC wglMakeContextCurrentARB = NULL;

PFNWGLGETPIXELFORMATATTRIBIVARBPROC wglGetPixelFormatAttribivARB = NULL;

PFNWGLGETPIXELFORMATATTRIBFVARBPROC wglGetPixelFormatAttribfvARB = NULL;

PFNWGLGETCURRENTREADDCARBPROC wglGetCurrentReadDCARB = NULL;

PFNGLBINDVERTEXARRAYPROC glBindVertexArray = NULL;

PFNGLBINDVERTEXBUFFERPROC glBindVertexBuffer = NULL;

PFNGLENABLEVERTEXATTRIBARRAYPROC glEnableVertexAttribArray = NULL;

PFNGLDISABLEVERTEXATTRIBARRAYPROC glDisableVertexAttribArray = NULL;

//GL Functions
PFNGLBINDBUFFERPROC glBindBuffer = NULL;

PFNGLBINDFRAMEBUFFERPROC glBindFramebuffer = NULL;

PFNGLBUFFERDATAPROC glBufferData = NULL;

PFNGLGENBUFFERSPROC glGenBuffers = NULL;

PFNGLCREATEVERTEXARRAYSPROC glGenVertexArrays = NULL; 

PFNGLGENFRAMEBUFFERSPROC glGenFramebuffers = NULL;

PFNGLVERTEXATTRIBPOINTERPROC glVertexAttribPointer = NULL;

PFNGLBUFFERSTORAGEPROC glBufferStorage = NULL;

PFNGLCREATEBUFFERSPROC glCreateBuffers = NULL;

PFNGLNAMEDBUFFERSTORAGEPROC glNamedBufferStorage = NULL;

PFNGLNAMEDBUFFERDATAPROC glNamedBufferData = NULL;

PFNGLCREATEPROGRAMPROC glCreateProgram = NULL;

PFNGLCREATESHADERPROC glCreateShader = NULL;

PFNGLATTACHSHADERPROC glAttachShader = NULL;

PFNGLSHADERSOURCEPROC glShaderSource = NULL;

PFNGLGETSHADERIVPROC glGetShaderiv = NULL;

PFNGLCOMPILESHADERPROC glCompileShader = NULL;

PFNGLLINKPROGRAMPROC glLinkProgram = NULL;

PFNGLUSEPROGRAMPROC glUseProgram = NULL;

PFNGLGETPROGRAMINFOLOGPROC glGetProgramInfoLog = NULL;


 bool LoadOpenGLExtensions(void) {

	wglGetCurrentReadDCARB = (PFNWGLGETCURRENTREADDCARBPROC)wglGetProcAddress("wglGetCurrentReadDCARB");
	ASSERT(!wglGetCurrentReadDCARB == NULL);

	wglMakeContextCurrentARB = (PFNWGLMAKECONTEXTCURRENTARBPROC) wglGetProcAddress("wglMakeContextCurrentARB");
	ASSERT (!wglMakeContextCurrentARB == NULL);

	wglGetPixelFormatAttribfvARB = (PFNWGLGETPIXELFORMATATTRIBFVARBPROC)wglGetProcAddress("wglGetPixelFormatAttribfvARB");
	ASSERT(!wglGetPixelFormatAttribfvARB == NULL);

	wglGetPixelFormatAttribivARB = (PFNWGLGETPIXELFORMATATTRIBIVARBPROC)wglGetProcAddress("wglGetPixelFormatAttribivARB");
	ASSERT (!wglGetPixelFormatAttribivARB == NULL);

	wglGetExtensionsStringARB = (PFNWGLGETEXTENSIONSSTRINGARBPROC)wglGetProcAddress("wglGetExtensionsStringARB");
	ASSERT (!wglGetExtensionsStringARB == NULL);

	wglChoosePixelFormatARB = (PFNWGLCHOOSEPIXELFORMATARBPROC)wglGetProcAddress("wglChoosePixelFormatARB");
	ASSERT (!wglChoosePixelFormatARB == NULL);

	wglCreateContextAttribsARB = (PFNWGLCREATECONTEXTATTRIBSARBPROC)wglGetProcAddress("wglCreateContextAttribsARB");
	ASSERT (!wglCreateContextAttribsARB == NULL);

	glBindBuffer = (PFNGLBINDBUFFERPROC)wglGetProcAddress("glBindBuffer");
	ASSERT (!glBindBuffer == NULL);

	glBindVertexBuffer = (PFNGLBINDVERTEXBUFFERPROC)wglGetProcAddress("glBindVertexBuffer");
	ASSERT(!glBindVertexBuffer == NULL);

	glBindFramebuffer = (PFNGLBINDFRAMEBUFFERPROC)wglGetProcAddress("glBindFramebuffer");
	ASSERT(!glBindFramebuffer == NULL);

	glGenBuffers = (PFNGLGENBUFFERSPROC)wglGetProcAddress("glGenBuffers");
	ASSERT (!glGenBuffers == NULL);

	glBufferData = (PFNGLBUFFERDATAPROC)wglGetProcAddress("glBufferData");
	ASSERT(!glBufferData == NULL);

	glGenVertexArrays = (PFNGLGENVERTEXARRAYSPROC)wglGetProcAddress("glGenVertexArrays");
	ASSERT(!glGenVertexArrays == NULL);

	glGenFramebuffers = (PFNGLGENFRAMEBUFFERSPROC)wglGetProcAddress("glGenFramebuffers");
	ASSERT(!glGenFramebuffers == NULL);

	glBindVertexArray = (PFNGLBINDVERTEXARRAYPROC)wglGetProcAddress("glBindVertexArray");
	ASSERT(!glBindVertexArray == NULL);

	glVertexAttribPointer = (PFNGLVERTEXATTRIBPOINTERPROC)wglGetProcAddress("glVertexAttribPointer");
	ASSERT (!glVertexAttribPointer == NULL);

	glEnableVertexAttribArray = (PFNGLENABLEVERTEXATTRIBARRAYPROC)wglGetProcAddress("glEnableVertexAttribArray");
	ASSERT(!glEnableVertexAttribArray == NULL);

	glDisableVertexAttribArray = (PFNGLDISABLEVERTEXATTRIBARRAYPROC)wglGetProcAddress("glDisableVertexAttribArray");
	ASSERT(!glDisableVertexAttribArray == NULL);

	glBufferStorage = (PFNGLBUFFERSTORAGEPROC)wglGetProcAddress("glBufferStorage");
	ASSERT(!glBufferStorage == NULL);

	glNamedBufferStorage = (PFNGLNAMEDBUFFERSTORAGEPROC)wglGetProcAddress("glNamedBufferStorage");

	ASSERT(!glNamedBufferStorage == NULL);

	glNamedBufferData = (PFNGLNAMEDBUFFERDATAPROC)wglGetProcAddress("glNamedBufferData");

	ASSERT(!glNamedBufferData == NULL);

	glCreateBuffers = (PFNGLCREATEBUFFERSPROC)wglGetProcAddress("glCreateBuffers");

	glCreateProgram = (PFNGLCREATEPROGRAMPROC)wglGetProcAddress("glCreateProgram");
	ASSERT(!glCreateProgram == NULL);

	glCreateShader = (PFNGLCREATESHADERPROC)wglGetProcAddress("glCreateShader");
	ASSERT(!glCreateShader == NULL);

	glAttachShader = (PFNGLATTACHSHADERPROC)wglGetProcAddress("glAttachShader");
	ASSERT(!glAttachShader == NULL);

	glShaderSource = (PFNGLSHADERSOURCEPROC)wglGetProcAddress("glShaderSource");
	ASSERT(!glShaderSource == NULL);

	glGetShaderiv = (PFNGLGETSHADERIVPROC)wglGetProcAddress("glGetShaderiv");
	ASSERT(!glGetShaderiv == NULL);

	glCompileShader = (PFNGLCOMPILESHADERPROC)wglGetProcAddress("glCompileShader");
	ASSERT(!glCompileShader == NULL);

	glLinkProgram = (PFNGLLINKPROGRAMPROC)wglGetProcAddress("glLinkProgram");
	ASSERT(!glLinkProgram == NULL);

	glUseProgram = (PFNGLUSEPROGRAMPROC)wglGetProcAddress("glUseProgram");
	ASSERT(!glUseProgram == NULL);

	glGetProgramInfoLog = (PFNGLGETPROGRAMINFOLOGPROC)wglGetProcAddress("glGetProgramInfoLog");
	ASSERT(!glUseProgram == NULL)
	
	return true;
}

 