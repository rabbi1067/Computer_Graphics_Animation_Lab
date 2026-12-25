#include <stdio.h>
#include <string.h>
#include <cmath>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

const GLint WIDTH = 800, HEIGHT = 600;
GLuint VBO, VAO, shader, u_colorLocation, u_transMatLocation;
GLuint smoothFBO, smoothRBO;               

int stage = 1;                             
float tx = -0.15f, ty = 0.0f, tz = 0.0f;    

// Tail points jnne
float topX = -0.53f;
float topY = 0.33f;
float midX = -0.54f;
float midY = 0.00f;
float botX = -0.55f;
float botY = -0.32f;

// Mouth points jnne
float upX = 0.57f;
float upY = 0.00f;
float cornerX = 0.57f;
float cornerY = 0.00f;
float lowX = 0.57f;
float lowY = 0.00f;

float bgColor[3] = { 0.75f, 0.89f, 0.99f };
float orange[3] = { 0.98f, 0.57f, 0.00f };
float yellow[3] = { 1.00f, 0.75f, 0.00f };
float white[3] = { 1.00f, 1.00f, 1.00f };
float black[3] = { 0.00f, 0.00f, 0.00f };

static const char* vShader = R"(
#version 330
in vec3 pos;
uniform mat4 u_transMat;
void main() {
    gl_Position = u_transMat * vec4(pos, 1.0);
}
)";

static const char* fShader = R"(
#version 330
out vec4 colour;
uniform vec3 u_color;
void main() {
    colour = vec4(u_color, 1.0);
}
)";

void CreateTriangle() {
    GLfloat vertices[280 * 3] = {
        -0.32f, 0.0f, 0.0f,   topX, topY, 0.0f,   midX, midY, 0.0f,
        -0.32f, 0.0f, 0.0f,   midX, midY, 0.0f,   botX, botY, 0.0f,

        0.0f, 0.27f, 0.0f,   0.0f, 0.55f, 0.0f,   0.27f, 0.22f, 0.0f,
        0.0f, -0.27f, 0.0f,   0.0f, -0.55f, 0.0f,   0.27f, -0.23f, 0.0f,

        -0.32f, 0.0f, 0.0f,   0.0f, 0.27f, 0.0f,   0.0f, -0.27f, 0.0f,

        0.0f, 0.27f, 0.0f,   0.27f, 0.22f, 0.0f,   cornerX, cornerY, 0.0f,
        0.27f, 0.22f, 0.0f,   upX, upY, 0.0f,   cornerX, cornerY, 0.0f,
        0.0f, 0.27f, 0.0f,   cornerX, cornerY, 0.0f,   0.0f, -0.27f, 0.0f,
        0.0f, -0.27f, 0.0f,   cornerX, cornerY, 0.0f,   0.27f, -0.23f, 0.0f,
        0.27f, -0.23f, 0.0f,   cornerX, cornerY, 0.0f,   lowX, lowY, 0.0f,

        -0.32f, 0.0f, 0.0f,   topX, topY, 0.0f,
        topX, topY, 0.0f,   midX, midY, 0.0f,
        midX, midY, 0.0f,   botX, botY, 0.0f,
        botX, botY, 0.0f,   -0.32f, 0.0f, 0.0f,

        0.0f, 0.27f, 0.0f,   0.0f, 0.55f, 0.0f,
        0.0f, 0.55f, 0.0f,   0.27f, 0.22f, 0.0f,
        0.0f, -0.27f, 0.0f,   0.0f, -0.55f, 0.0f,
        0.0f, -0.55f, 0.0f,   0.27f, -0.23f, 0.0f,

        -0.32f, 0.0f, 0.0f,   0.0f, 0.27f, 0.0f,
        -0.32f, 0.0f, 0.0f,   0.0f, -0.27f, 0.0f,
        0.0f, 0.27f, 0.0f,   0.0f, -0.27f, 0.0f,
        0.0f, 0.27f, 0.0f,   0.27f, 0.22f, 0.0f,
        0.27f, 0.22f, 0.0f,   upX, upY, 0.0f,
        upX, upY, 0.0f,   cornerX, cornerY, 0.0f,
        cornerX, cornerY, 0.0f,   lowX, lowY, 0.0f,
        lowX, lowY, 0.0f,   0.27f, -0.23f, 0.0f,
        0.27f, -0.23f, 0.0f,   0.0f, -0.27f, 0.0f,
    };

    float radius[2] = { 0.050f, 0.029f };
    int k = 64 * 3;

    for (int c = 0; c < 2; c++) {
        float rx = radius[c];
        float ry = radius[c] * WIDTH / HEIGHT;    

        for (int i = 0; i < 36; i++) {
            float a1 = i * 10 * 3.14159f / 180;
            float a2 = (i + 1) * 10 * 3.14159f / 180;

            vertices[k++] = 0.35f;
            vertices[k++] = 0.05f;
            vertices[k++] = 0.0f;

            vertices[k++] = 0.35f + rx * cos(a1);
            vertices[k++] = 0.05f + ry * sin(a1);
            vertices[k++] = 0.0f;

            vertices[k++] = 0.35f + rx * cos(a2);
            vertices[k++] = 0.05f + ry * sin(a2);
            vertices[k++] = 0.0f;
        }
    }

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

void CreateSmoothBuffer(int width, int height) {
    glGenFramebuffers(1, &smoothFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, smoothFBO);

    glGenRenderbuffers(1, &smoothRBO);
    glBindRenderbuffer(GL_RENDERBUFFER, smoothRBO);
    glRenderbufferStorageMultisample(GL_RENDERBUFFER, 4, GL_RGBA8, width, height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, smoothRBO);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void AddShader(GLuint program, const char* code, GLenum type) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &code, NULL);
    glCompileShader(shader);
    glAttachShader(program, shader);
    glDeleteShader(shader);
}

void CompileShaders() {
    shader = glCreateProgram();
    AddShader(shader, vShader, GL_VERTEX_SHADER);
    AddShader(shader, fShader, GL_FRAGMENT_SHADER);
    glLinkProgram(shader);
    glValidateProgram(shader);

    u_colorLocation = glGetUniformLocation(shader, "u_color");
    u_transMatLocation = glGetUniformLocation(shader, "u_transMat");
}

void MouseClickCallback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        stage++;
        tx += 0.1f;     

        if (stage == 2) {

            topX = -0.53f;
            topY = 0.32f;
            midX = -0.535f;
            midY = -0.01f;
            botX = -0.54f;
            botY = -0.34f;

            upX = 0.59f;
            upY = 0.03f;
            cornerX = 0.41f;
            cornerY = -0.11f;
            lowX = 0.56f;
            lowY = -0.17f;

            bgColor[0] = 0.79f;
            bgColor[1] = 0.98f;
            bgColor[2] = 0.83f;
        }
        else if (stage == 3) {

            topX = -0.73f;
            topY = 0.28f;
            midX = -0.60f;
            midY = -0.08f;
            botX = -0.70f;
            botY = -0.40f;

      
            upX = 0.59f;
            upY = 0.03f;
            cornerX = 0.41f;
            cornerY = -0.11f;
            lowX = 0.57f;
            lowY = -0.21f;

            bgColor[0] = 0.99f;
            bgColor[1] = 0.96f;
            bgColor[2] = 0.65f;
        }
        else if (stage == 4) {

            topX = -0.78f;
            topY = 0.28f;
            midX = -0.64f;
            midY = -0.04f;
            botX = -0.75f;
            botY = -0.29f;

            upX = 0.59f;
            upY = 0.03f;
            cornerX = 0.42f;
            cornerY = -0.12f;
            lowX = 0.58f;
            lowY = -0.23f;

            bgColor[0] = 0.98f;
            bgColor[1] = 0.77f;
            bgColor[2] = 0.87f;
        }
        else if (stage == 5) {

            topX = -0.62f;
            topY = 0.28f;
            midX = -0.53f;
            midY = 0.01f;
            botX = -0.55f;
            botY = -0.32f;

            upX = 0.55f;
            upY = 0.02f;
            cornerX = 0.41f;
            cornerY = -0.09f;
            lowX = 0.50f;
            lowY = -0.11f;

            bgColor[0] = 0.99f;
            bgColor[1] = 0.83f;
            bgColor[2] = 0.71f;
        }
        else if (stage == 6) {

            topX = -0.74f;
            topY = 0.26f;
            midX = -0.62f;
            midY = -0.06f;
            botX = -0.66f;
            botY = -0.37f;

            upX = 0.55f;
            upY = 0.00f;
            cornerX = 0.55f;
            cornerY = 0.00f;
            lowX = 0.55f;
            lowY = 0.00f;

            bgColor[0] = 0.78f;
            bgColor[1] = 0.75f;
            bgColor[2] = 0.99f;
        }
        else {

            stage = 1;
            tx = -0.15f;

            topX = -0.53f;
            topY = 0.33f;
            midX = -0.54f;
            midY = 0.00f;
            botX = -0.55f;
            botY = -0.32f;

            upX = 0.57f;
            upY = 0.00f;
            cornerX = 0.57f;
            cornerY = 0.00f;
            lowX = 0.57f;
            lowY = 0.00f;

            bgColor[0] = 0.75f;
            bgColor[1] = 0.89f;
            bgColor[2] = 0.99f;
        }

        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        CreateTriangle();
    }
}

int main() {
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Fish Animation", NULL, NULL);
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
    CreateSmoothBuffer(bufferWidth, bufferHeight);

    glfwSetMouseButtonCallback(window, MouseClickCallback);

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        glBindFramebuffer(GL_FRAMEBUFFER, smoothFBO);

        glClearColor(bgColor[0], bgColor[1], bgColor[2], 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shader);

        float translationMatrix[16] = {
            1.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 1.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 1.0f, 0.0f,
            tx,   ty,   tz,   1.0f
        };
        glUniformMatrix4fv(u_transMatLocation, 1, GL_FALSE, translationMatrix);

        glBindVertexArray(VAO);
        glUniform3fv(u_colorLocation, 1, orange);    
        glDrawArrays(GL_TRIANGLES, 0, 12);

        glUniform3fv(u_colorLocation, 1, yellow);    
        glDrawArrays(GL_TRIANGLES, 12, 18);

        glUniform3fv(u_colorLocation, 1, black);    
        glDrawArrays(GL_LINES, 30, 34);

        glUniform3fv(u_colorLocation, 1, white);    
        glDrawArrays(GL_TRIANGLES, 64, 108);

        glUniform3fv(u_colorLocation, 1, black);    
        glDrawArrays(GL_TRIANGLES, 172, 108);

        glBindVertexArray(0);

        glBindFramebuffer(GL_READ_FRAMEBUFFER, smoothFBO);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
        glBlitFramebuffer(0, 0, bufferWidth, bufferHeight, 0, 0, bufferWidth, bufferHeight,
            GL_COLOR_BUFFER_BIT, GL_NEAREST);

        glfwSwapBuffers(window);
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shader);
    glDeleteFramebuffers(1, &smoothFBO);
    glDeleteRenderbuffers(1, &smoothRBO);

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}