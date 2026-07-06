// =============================================================================
// 3D Soccer Tactics Board  --  Phase 0: Scaffolding
// -----------------------------------------------------------------------------
// This is Phase 0 of a 6-phase project. It stands up nothing but the rendering
// skeleton: a portable CMake/FetchContent build, an OpenGL 4.3 core context, a
// glad loader, and a single flat-green quad drawn as a soccer pitch (105 x 68
// meters, centered on the origin) under an orthographic camera.
//
// Deliberately NOT in this phase: ImGui, player entities, instancing, mouse
// picking, JSON save/load, and any perspective camera. Those come later.
//
// Phase 1 will add:
//   - Player instances rendered on the pitch (instanced rendering).
//   - Per-team colors so the two sides are visually distinct.
//
// OpenGL 4.3 core is chosen now (and capped there) so compute shaders remain
// available for a possible ball-physics stretch goal without pulling in
// features beyond 4.3.
// =============================================================================

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <cstdio>
#include <cstdlib>

// --- Pitch dimensions (meters, world units) ---------------------------------
static constexpr float kPitchLength = 105.0f; // x extent
static constexpr float kPitchWidth  = 68.0f;  // y extent
static constexpr float kPadding     = 0.10f;  // ~10% padding on each side

// --- Minimal shaders (embedded to keep the build a single, path-free exe) ----
static const char* kVertexShaderSrc = R"(#version 430 core
layout (location = 0) in vec2 aPos;
uniform mat4 uProjection;
void main() {
    gl_Position = uProjection * vec4(aPos, 0.0, 1.0);
}
)";

static const char* kFragmentShaderSrc = R"(#version 430 core
out vec4 FragColor;
void main() {
    FragColor = vec4(0.15, 0.55, 0.20, 1.0); // flat pitch green
}
)";

// Compute an orthographic projection that shows the padded pitch and preserves
// its 105:68 aspect ratio regardless of the window's aspect (letterboxed, never
// stretched or cropped).
static glm::mat4 makeProjection(int fbWidth, int fbHeight) {
    float halfX = (kPitchLength * 0.5f) * (1.0f + kPadding);
    float halfY = (kPitchWidth  * 0.5f) * (1.0f + kPadding);

    const float worldAspect  = halfX / halfY;
    const float windowAspect =
        (fbHeight > 0) ? static_cast<float>(fbWidth) / static_cast<float>(fbHeight)
                       : worldAspect;

    if (windowAspect > worldAspect) {
        halfX = halfY * windowAspect; // window is wider -> grow horizontal view
    } else {
        halfY = halfX / windowAspect; // window is taller -> grow vertical view
    }

    return glm::ortho(-halfX, halfX, -halfY, halfY, -1.0f, 1.0f);
}

static void framebufferSizeCallback(GLFWwindow* /*window*/, int width, int height) {
    glViewport(0, 0, width, height);
}

static void keyCallback(GLFWwindow* window, int key, int /*scancode*/, int action,
                        int /*mods*/) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}

static GLuint compileShader(GLenum type, const char* src) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint ok = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        std::fprintf(stderr, "Shader compile error: %s\n", log);
    }
    return shader;
}

static GLuint buildProgram() {
    GLuint vs = compileShader(GL_VERTEX_SHADER, kVertexShaderSrc);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, kFragmentShaderSrc);

    GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);

    GLint ok = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetProgramInfoLog(program, sizeof(log), nullptr, log);
        std::fprintf(stderr, "Program link error: %s\n", log);
    }

    glDeleteShader(vs);
    glDeleteShader(fs);
    return program;
}

int main() {
    if (!glfwInit()) {
        std::fprintf(stderr, "Failed to initialize GLFW\n");
        return EXIT_FAILURE;
    }

    // Request an OpenGL 4.3 core context.
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);

    GLFWwindow* window =
        glfwCreateWindow(1050, 680, "Tactics Board - Phase 0", nullptr, nullptr);
    if (!window) {
        std::fprintf(stderr, "Failed to create GLFW window\n");
        glfwTerminate();
        return EXIT_FAILURE;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // vsync

    // Load GL functions for the current context.
    int version = gladLoadGL(glfwGetProcAddress);
    if (version == 0) {
        std::fprintf(stderr, "Failed to initialize glad\n");
        glfwDestroyWindow(window);
        glfwTerminate();
        return EXIT_FAILURE;
    }

    std::printf("OpenGL version: %s\n", glGetString(GL_VERSION));

    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetKeyCallback(window, keyCallback);

    // --- Pitch geometry: one quad, two triangles, in world-space meters ------
    // Centered at the origin, spanning [-52.5, 52.5] x [-34, 34].
    const float hx = kPitchLength * 0.5f;
    const float hy = kPitchWidth * 0.5f;
    const float vertices[] = {
        -hx, -hy,
         hx, -hy,
         hx,  hy,
        -hx,  hy,
    };
    const unsigned int indices[] = {0, 1, 2, 2, 3, 0};

    GLuint vao = 0, vbo = 0, ebo = 0;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

    GLuint program = buildProgram();
    const GLint projLoc = glGetUniformLocation(program, "uProjection");

    // --- Render loop ---------------------------------------------------------
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        int fbWidth = 0, fbHeight = 0;
        glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
        const glm::mat4 projection = makeProjection(fbWidth, fbHeight);

        glClearColor(0.08f, 0.09f, 0.11f, 1.0f); // dark backdrop around pitch
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(program);
        glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));

        glBindVertexArray(vao);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);

        glfwSwapBuffers(window);
    }

    // --- Cleanup -------------------------------------------------------------
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &ebo);
    glDeleteProgram(program);

    glfwDestroyWindow(window);
    glfwTerminate();
    return EXIT_SUCCESS;
}
