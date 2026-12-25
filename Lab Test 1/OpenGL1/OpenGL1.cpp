#include <stdio.h>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <math.h>

const GLint WIDTH = 800, HEIGHT = 600;

GLuint VBO, VAO, shader;
GLuint uniformColor, uniformOffset;

// Pure Red Color
float color[3] = { 1.0f, 0.0f, 0.0f };

// Vertex Shader
static const char* vShader = R"(
#version 330

layout (location = 0) in vec3 pos;

uniform float xOffset;

void main() {
    gl_Position = vec4(pos.x + xOffset, pos.y, pos.z, 1.0);
}
)";

// Fragment Shader
static const char* fShader = R"(
#version 330

out vec4 colour;
uniform vec3 u_color;

void main() {
    colour = vec4(u_color, 1.0);
}
)";

// Create Kite Using Triangles
void CreateTriangle() {

    GLfloat vertices[] = {

        // Upper Left Triangle
         0.0f,  0.65f, 0.0f,
        -0.28f, 0.0f,  0.0f,
         0.0f,  0.0f,  0.0f,

         // Upper Right Triangle
          0.0f,  0.65f, 0.0f,
          0.0f,  0.0f,  0.0f,
          0.28f, 0.0f,  0.0f,

          // Lower Left Triangle
          -0.28f, 0.0f,  0.0f,
           0.0f, -0.65f, 0.0f,
           0.0f,  0.0f,  0.0f,

           // Lower Right Triangle
            0.0f,  0.0f,  0.0f,
            0.0f, -0.65f, 0.0f,
            0.28f, 0.0f,  0.0f,

            // Left Tail Triangle
            -0.10f, -0.73f, 0.0f,
             0.0f,  -0.78f, 0.0f,
            -0.10f, -0.83f, 0.0f,

            // Right Tail Triangle
             0.0f,  -0.78f, 0.0f,
             0.10f, -0.73f, 0.0f,
             0.10f, -0.83f, 0.0f
    };

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices),
        vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT,
        GL_FALSE, 0, 0);

    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

// Add Shader
void AddShader(GLuint program, const char* code, GLenum type) {

    GLuint sh = glCreateShader(type);

    glShaderSource(sh, 1, &code, NULL);
    glCompileShader(sh);

    glAttachShader(program, sh);
    glDeleteShader(sh);
}

// Compile Shaders
void CompileShaders() {

    shader = glCreateProgram();

    AddShader(shader, vShader, GL_VERTEX_SHADER);
    AddShader(shader, fShader, GL_FRAGMENT_SHADER);

    glLinkProgram(shader);
    glValidateProgram(shader);

    uniformColor = glGetUniformLocation(shader, "u_color");
    uniformOffset = glGetUniformLocation(shader, "xOffset");
}

int main() {

    if (!glfwInit())
        return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(
        WIDTH, HEIGHT, "Moving Kite", NULL, NULL
    );

    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    glewExperimental = GL_TRUE;

    if (glewInit() != GLEW_OK)
        return -1;

    glViewport(0, 0, WIDTH, HEIGHT);

    // Background Color
    glClearColor(0.35f, 0.85f, 0.90f, 1.0f);

    CreateTriangle();
    CompileShaders();

    while (!glfwWindowShouldClose(window)) {

        glfwPollEvents();

        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shader);

        // Red Kite
        glUniform3f(uniformColor,
            color[0], color[1], color[2]);

        // Left To Right Animation
        float offset = -0.72f + fmod(glfwGetTime() * 0.3f, 1.44f);

        glUniform1f(uniformOffset, offset);

        glBindVertexArray(VAO);

        glDrawArrays(GL_TRIANGLES, 0, 18);

        glBindVertexArray(0);

        glfwSwapBuffers(window);
    }

    glDeleteProgram(shader);
    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}