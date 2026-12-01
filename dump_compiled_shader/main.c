
#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

void save_program_binary(GLuint program, const char* filepath) {
    GLint binaryLength = 0;
    glGetProgramiv(program, GL_PROGRAM_BINARY_LENGTH, &binaryLength);
    if (binaryLength <= 0) {
        printf("No program binary available.\n");
        return;
    }

    unsigned char* binary = malloc(binaryLength);
    GLsizei written = 0;
    GLenum binaryFormat = 0;

    // Retrieve the compiled program binary.
    glGetProgramBinary(program, binaryLength, &written, &binaryFormat, binary);

    if (written <= 0) {
        printf("Failed to retrieve program binary.\n");
        free(binary);
        return;
    }

    FILE* file = fopen(filepath, "wb");
    fwrite(binary, 1, written, file);
    fclose(file);

    printf("Program binary saved: %s\n", filepath);
    printf("Binary size: %d bytes\n", written);
    printf("Binary format: 0x%X\n", binaryFormat);
    free(binary);
}

char* read_file(const char* filepath) {
    FILE* f = fopen(filepath, "rb");

    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    fseek(f, 0, SEEK_SET);

    char* buffer = malloc((size_t)len + 1);
    size_t bytesRead = fread(buffer, 1, (size_t)len, f);
    buffer[len] = '\0';

    fclose(f);
    return buffer;
}

GLuint compile_shader(GLenum type, const char* source) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);
    return shader;
}


GLuint create_program(const char* vertexSource, const char* fragmentSource) {
    char* vsrc = read_file(vertexSource);
    char* fsrc = read_file(fragmentSource);

    GLuint vertex = compile_shader(GL_VERTEX_SHADER, vsrc);
    GLuint fragment = compile_shader(GL_FRAGMENT_SHADER, fsrc);

    free(vsrc);
    free(fsrc);
 
    GLuint program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);

    // Request a retrievable program binary BEFORE linking.
    if (GLEW_ARB_get_program_binary || GLEW_VERSION_4_1)
        glProgramParameteri(program, GL_PROGRAM_BINARY_RETRIEVABLE_HINT, GL_TRUE);

    glLinkProgram(program);
    GLint linked = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &linked);

    if (linked == GL_TRUE) {
        printf("Shader program linked successfully.\n");

        if (GLEW_ARB_get_program_binary || GLEW_VERSION_4_1)
            save_program_binary(program, "shader_program.bin");
        else
            printf("Program binary retrieval is unsupported.\n");
    }
    else {
        char infoLog[1024];
        glGetProgramInfoLog(program, sizeof(infoLog), NULL, infoLog);

        printf("Program linking failed:\n%s\n", infoLog);

        glDeleteProgram(program);
        program = 0;
    }

    glDeleteShader(vertex);
    glDeleteShader(fragment);
    return program;
}


void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

int main(void) {

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 800, "Rotating Square", NULL, NULL);

    glfwMakeContextCurrent(window);

    glewExperimental = GL_TRUE;

    glewInit();

    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    GLuint program = create_program("vertex.shader", "fragment.shader");

    GLint angleLocation = glGetUniformLocation(program, "angle");

    float vertices[] = {
         0.5f, -0.5f, 0.0f,  // 0 Bottom right
        -0.5f, -0.5f, 0.0f,  // 1 Bottom left
        -0.5f,  0.5f, 0.0f,  // 2 Top left
         0.5f,  0.5f, 0.0f   // 3 Top right
    };

    unsigned int indices[] = {
        0, 1, 3,
        1, 2, 3
    };

    GLuint VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

    while (!glfwWindowShouldClose(window)) {

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(program);

        float angle = -(float)glfwGetTime();

        glUniform1f(angleLocation, angle);
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteProgram(program);

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
