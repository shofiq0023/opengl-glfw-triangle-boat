#include <stdio.h>
#include <string.h>
#include <GL\glew.h>
#include <GLFW\glfw3.h>

const GLint WIDTH = 800, HEIGHT = 600;
GLuint VBO, VAO, shader;

// Vertex Shader code
static const char* vShader = R"(
#version 330
in vec3 pos;
void main()
{
    gl_Position = vec4(pos.x, pos.y, pos.z, 1.0);
}
)";


// Fragment Shader
static const char* fShader = R"(
#version 330
out vec4 colour;
void main()
{
    colour = vec4(0.0, 1.0, 1.0, 1.0);
}
)";

void CreateTriangle() {

    GLfloat vertices[] = {
         // Top left shape
        -0.300f, -0.18f, 0.0f, 
        -0.005f, -0.48f, 0.0f, 
        -0.005f,  0.50f, 0.0f, 

         // Top right shape
         0.300f, -0.18f, 0.0f,
         0.005f, -0.48f, 0.0f,
         0.005f,  0.50f, 0.0f,

         // Bottom shape
        -0.48f, -1.00f, 0.0f,
         0.48f, -1.00f, 0.0f,
         0.00f, -0.52f, 0.0f,

         // Middle left shape
        -1.00f,  0.02f, 0.0f,
        -0.31f, -0.18f, 0.0f,
        -0.23f,  0.02f, 0.0f,

         // Middle left shape
         1.00f,  0.02f, 0.0f,
         0.31f, -0.18f, 0.0f,
         0.22f,  0.02f, 0.0f,

         // Bottom left shape
        -1.0f,  0.0f, 0.0f,
        -0.5f, -1.0f, 0.0f,
         0.0f, -0.5f, 0.0f,
        -1.0f,  0.0f, 0.0f,
         0.0f, -0.5f, 0.0f,
        -0.3f, -0.2f, 0.0f,
        
         // Bottom right shape
         1.0f,  0.0f, 0.0f,
         0.5f, -1.0f, 0.0f,
         0.0f, -0.5f, 0.0f,
         1.0f,  0.0f, 0.0f,
         0.0f, -0.5f, 0.0f,
         0.3f, -0.2f, 0.0f,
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
}


int main() {
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Test Window", NULL, NULL);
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

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shader); 
        
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 27);
        glBindVertexArray(0);
        glfwSwapBuffers(window);
    }

    return 0;
}
