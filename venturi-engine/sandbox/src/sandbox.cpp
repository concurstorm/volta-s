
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
#include "event.h"
#include "glm.hpp"
#include "vec2.hpp"
#include "vec3.hpp"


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

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(640, 480, "Venturi Engine", NULL, NULL);
    
    if (!window) {
        glfwTerminate();
    }
    glfwSetKeyCallback(window, KeyCallBack);
    
    

   glfwMakeContextCurrent(window);
   LoadOpenGLExtensions();
   const GLubyte* glVersion = glGetString(GL_VERSION);
   const GLubyte* glVendor = glGetString(GL_VENDOR);
   VE_CORE_INFO("OpenGL Info: {0}", glVersion ? reinterpret_cast<const char*>(glVersion) : "NOT ACTIVE");


    
   // RegisterWindow(hInstance, 0);

    GLint fourComponentAttributes = 4;

    GLuint vertexArrayObject[1]; // only to store the names or number of vertex arrays created

    GLuint vertexBufferObjects[3];

    GLuint frameBufferObject[1];


   PrintToDebug("hello");
  
  struct Vertex {
      glm::vec2 v_Position;
      glm::vec3 v_Color;
    
  };
   
   Vertex vertexAttributeArray[3] = { 
       { {-0.6f, -0.4f},    { 1.f, 0.f, 0.f } },
       { {0.6f, -0.4f },    { 0.f, 1.f, 0.f } },
       { { 0.f, 0.6f  },    { 0.f, 0.f, 1.f } }
  };
//DEFINE SHADER USER INPUT DATA 

   static const char* vertexShaderSource = R"(
#version 330 core
layout(location = 0) in vec2 a_Position;
layout(location = 1) in vec3 a_Color;

out vec3 v_Color;

void main()
{
    v_Color = a_Color;
    gl_Position = vec4(a_Position, 0.0, 1.0);
}
)";

   static const char* fragmentShaderSource = R"(
#version 330 core
in vec3 v_Color;
out vec4 fragment;

void main()
{
    fragment = vec4(v_Color, 1.0);
}
)";


   glGenVertexArrays(1, vertexArrayObject);

   glGenFramebuffers(1, frameBufferObject);

   GLuint frameBuffer = frameBufferObject[0];
   GLuint vertexArray1 = vertexArrayObject[0]; //all of the generated vertex arrays elements get placed individually to be bound
  //    ////vertex arrays store only the format and buffer objects
  //    
    glBindVertexArray(vertexArray1);

    //glBindFramebuffer(GL_FRAMEBUFFER, frameBuffer);
      
    PrintToDebug(L"2");

    //vertex buffer data
    glGenBuffers(1, vertexBufferObjects); 
    GLuint vertexBuffer1 = vertexBufferObjects[0];
    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer1); //Buffer objects get stored in the VAO as well as the format 
    glBufferStorage(GL_ARRAY_BUFFER, sizeof(vertexAttributeArray), vertexAttributeArray, GL_DYNAMIC_STORAGE_BIT);
     

    GLuint glProgram = glCreateProgram();
    
    
        //create vertex shader
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    //input vertex shader src
    glShaderSource(vertexShader, 1, &vertexShaderSource,NULL);
    glCompileShader(vertexShader);
    VE_CORE_INFO("Shader Source ");


    GLint success;
    char infoLog[512];

   
   

   // GLuint frameBufferShader = glCreateShader(GL_FRAMEBUFFER);
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
   // //input fragment shader src
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
   glCompileShader(fragmentShader);





    

    //glCompileShader(frameBufferShader);

    glAttachShader(glProgram, vertexShader);
    //glAttachShader(glProgram, frameBufferShader);
    glAttachShader(glProgram, fragmentShader);
    glLinkProgram(glProgram);


    
    
    // Position (location = 0, 2 floats)
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, v_Position));
    glEnableVertexAttribArray(0);

    // Color (location = 1, 3 floats)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, v_Color));
    glEnableVertexAttribArray(1);

    
    while (!glfwWindowShouldClose(window))
    {
        //Render here
        glViewport(0, 0, 640, 480);
        
       glClear(GL_COLOR_BUFFER_BIT);


    glUseProgram(glProgram);
    glBindVertexArray(vertexArray1);
    glDrawArrays(GL_TRIANGLES, 0, 3);


        glfwSwapBuffers(window);
        glfwPollEvents();

    }

    glfwDestroyWindow(window);

    glfwTerminate();

    
    
    
    MSG msg = { };

    while (GetMessage(&msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
}

