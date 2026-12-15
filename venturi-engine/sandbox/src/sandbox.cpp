
#include <windows.h>
#include "opengl/opengl.h"
#include "bassline.h"
#include "assertions.h"
#include "window.h"
#include "debugger.h"
#include <cstddef>
#include <cstdlib>
#include "platform.h"
#include "logger.h"
#include "application.h"
#include "GL/GL.h"
#include "graphics.h"
#include <GLFW/glfw3.h>
#include "core.h"
#include <spdlog/spdlog.h>
#include <string>


int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow)
{
    //run script in this case batch file to start up aux library exe or pipes before calling create file to connect pipe
    //since pipe is waiting for an instance to call it after CreateNamedPipe was called.
   system("auxillary_libraries.bat"); 

    //Connect this exe to server process to access 3rd party libs.

   CreateFileA("\\.\pipe\auxillary_libraries", GENERIC_READ | GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_ARCHIVE, NULL);

   InitializeConsole();

   Core::Logger::Init();
   VE_CORE_TRACE("Core Log Initialized!");
   VE_TRACE("Sandbox Log Initialized!");

   // Application* sandbox = new Application;
 
 //   sandbox->Run();

    GLFWwindow* window;

    if (!glfwInit()) {
        return -1;
    }

    window = glfwCreateWindow(640, 480, "Venturi Engine", NULL, NULL);
    
    if (!window) {
        glfwTerminate();
    }

   glfwMakeContextCurrent(window);
    const GLubyte* glVersion = glGetString(GL_VERSION);
    const GLubyte* glVendor = glGetString(GL_VENDOR);
   VE_CORE_INFO("OpenGL Info: {0}", glVersion ? reinterpret_cast<const char*>(glVersion) : "NOT ACTIVE");


    while (!glfwWindowShouldClose(window))
    {
        //Render here
        glClearColor(0.1f, 0.4f, 0.6f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glfwSwapBuffers(window);
        glfwPollEvents();

    }

    glfwTerminate();
    
    RegisterWindow(hInstance, 0);

    GLint fourComponentAttributes = 4;

    GLuint vertexArrayObject[1]; // only to store the names or number of vertex arrays created

    GLuint vertexBufferObjects[3];

    GLuint frameBufferObject[1];

   FLOAT vertexAttributeArray[] = { 
    //Position Attributes
    -0.5f, -0.5f, // Bottom-left vertex
    0.5f, -0.5f, // Bottom-right vertex
    0.0f,  0.5f, // Top vertex
   
  };

   PrintToDebug("hello");
  //interleaved attribute stream
  struct Vertex {
    GLfloat position[3];

    GLfloat normal[3];

    GLubyte color[4];
  };
   
//DEFINE SHADER USER INPUT DATA 

  std::string vertexSource = R"(
    #VERSION 330 CORE

layout(location = 0) in vec3 a_Position
out vec3 v_Position;

void main()
{
    v_Position = a_Position;

    gl_Position = vec4(a_Position, 1.0);
}

)";




   glGenVertexArrays(1, vertexArrayObject);

   glGenFramebuffers(1, frameBufferObject);

   GLuint frameBuffer = frameBufferObject[0];
   GLuint vertexArray1 = vertexArrayObject[0]; //all of the generated vertex arrays elements get placed individually to be bound
  //    ////vertex arrays store only the format and buffer objects
  //    
    glBindVertexArray(vertexArray1);

    glBindFramebuffer(GL_FRAMEBUFFER, frameBuffer);
      
    PrintToDebug(L"2");
    glGenBuffers(1, vertexBufferObjects); 
    
    GLuint vertexBuffer1 = vertexBufferObjects[0];
      
    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer1); //Buffer objects get stored in the VAO as well as the format 
      
    glBufferStorage(GL_ARRAY_BUFFER, sizeof(vertexAttributeArray), vertexAttributeArray, GL_DYNAMIC_STORAGE_BIT);
     
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(vertexAttributeArray), 0); //attrib index 1 is position
    glEnableVertexAttribArray(0); //In order to access the attributes you must call this

    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(vertexAttributeArray), 0); //attrib index 1
    glEnableVertexAttribArray(1);

    GLuint vertexProgram = glCreateProgram();
    GLuint fragmentProgram = glCreateProgram();
    GLuint frameBufferProgram = glCreateProgram();
    
        //create vertex shader
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER_BIT);
    GLuint frameBufferShader = glCreateShader(GL_FRAMEBUFFER);
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER_BIT);

    glAttachShader(vertexProgram, vertexShader);
    glAttachShader(frameBufferProgram, frameBufferShader);
    glAttachShader(fragmentProgram, fragmentShader);

    //glShaderSource(vertexShader, sizeof(vertexShaderSource2D), vertexShaderSource2D,NULL);
    

    glCompileShader(vertexShader);
    glCompileShader(frameBufferShader);
    glCompileShader(fragmentShader);

    glLinkProgram(vertexProgram);
    glLinkProgram(fragmentProgram);
    glLinkProgram(frameBufferProgram);

    glUseProgram(vertexProgram);
    glUseProgram(frameBufferProgram);
    glUseProgram(fragmentProgram);
    
    PrintToDebug(L"WOW");
    
    //PrintToDebug(glGetShaderiv(vertexShader, GL_COMPILE_STATUS, NULL));
    glDrawArrays(GL_TRIANGLES, 0, 2);
    
    MSG msg = { };

    while (GetMessage(&msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
}

