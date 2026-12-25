#include <stdio.h>
#include <string.h>
#include <GL\glew.h>
#include <GLFW\glfw3.h>

const GLint WIDTH = 844, HEIGHT = 600;
GLuint VBO, VAO, shader;

static const char* vShader = "                                                \n\
#version 330                                                                  \n\
layout (location = 0) in vec3 pos;                                            \n\
void main()                                                                   \n\
{                                                                             \n\
    gl_Position = vec4(pos.x, pos.y, pos.z, 1.0);                             \n\
}";

static const char* fShader = "                                                \n\
#version 330                                                                  \n\
out vec4 colour;                                                              \n\
uniform vec4 triangleColor;                                                   \n\
void main()                                                                   \n\
{                                                                             \n\
    colour = triangleColor;                                                   \n\
}";


void CreateTriangle() {

  
    GLfloat vertices[] =
    {
        // 1. Middle Sail  Left Triangle
        -0.0047f,  0.5178f, 0.0f,
        -0.3178f, -0.0344f, 0.0f,
        -0.0047f, -0.2072f, 0.0f,

        // 2. Middle Sail  Right Triangle
         0.0047f,  0.5178f, 0.0f,
         0.0047f, -0.2072f, 0.0f,
         0.3178f, -0.0344f, 0.0f,

         // 3. Left Wing (thin top triangle)
         -0.8335f,  0.2505f, 0.0f,
         -0.2781f,  0.0623f, 0.0f,
         -0.3271f, -0.0293f, 0.0f,

         // 4. Right Wing (thin top triangle)
          0.8335f,  0.2505f, 0.0f,
          0.3271f, -0.0293f, 0.0f,
          0.2781f,  0.0623f, 0.0f,

          // 5. Left Boat
          -0.8632f,  0.2526f, 0.0f,
          -0.4864f, -0.6551f, 0.0f,
          -0.0103f, -0.2184f, 0.0f,

          // 6. Right Boat
           0.8632f,  0.2526f, 0.0f,
           0.0103f, -0.2184f, 0.0f,
           0.4864f, -0.6551f, 0.0f,

           // 7. Bottom Part
            0.0000f, -0.2249f, 0.0f,
           -0.4754f, -0.6608f, 0.0f,
            0.4754f, -0.6608f, 0.0f
    };

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void AddShader(GLuint program, const char* code, GLenum type) {
    GLuint theShader = glCreateShader(type);
    glShaderSource(theShader, 1, &code, NULL);
    glCompileShader(theShader);

    GLint result = 0;
    GLchar eLog[1024] = { 0 };
    glGetShaderiv(theShader, GL_COMPILE_STATUS, &result);
    if (!result) {
        glGetShaderInfoLog(theShader, sizeof(eLog), NULL, eLog);
        printf("Error compiling the %d shader: '%s'\n", type, eLog);
        return;
    }

    glAttachShader(program, theShader);
    glDeleteShader(theShader);
}

void CompileShaders() {
    shader = glCreateProgram();
    if (!shader) {
        printf("Error creating shader program!\n");
        return;
    }

    AddShader(shader, vShader, GL_VERTEX_SHADER);
    AddShader(shader, fShader, GL_FRAGMENT_SHADER);

    GLint result = 0;
    GLchar eLog[1024] = { 0 };

    glLinkProgram(shader);
    glGetProgramiv(shader, GL_LINK_STATUS, &result);
    if (!result) {
        glGetProgramInfoLog(shader, sizeof(eLog), NULL, eLog);
        printf("Error linking program: '%s'\n", eLog);
        return;
    }

    glValidateProgram(shader);
    glGetProgramiv(shader, GL_VALIDATE_STATUS, &result);
    if (!result) {
        glGetProgramInfoLog(shader, sizeof(eLog), NULL, eLog);
        printf("Error validating program: '%s'\n", eLog);
        return;
    }
}


int main() {
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Triangle Boat", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    int bufferWidth, bufferHeight;
    glfwGetFramebufferSize(window, &bufferWidth, &bufferHeight);
    glViewport(0, 0, bufferWidth, bufferHeight);

    CreateTriangle();
    CompileShaders();

    GLint colorLocation = glGetUniformLocation(shader, "triangleColor");

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        glClearColor(1.0f, 0.965f, 0.682f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shader);

        glUniform4f(colorLocation, 0.027f, 0.588f, 0.792f, 1.0f);

        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 21);
        glBindVertexArray(0);

        glUseProgram(0);

        glfwSwapBuffers(window);
    }

    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);
    glDeleteProgram(shader);
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}