#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <sstream>

#include "core/mesh.h"
#include "core/assimpLoader.h"
#include "core/Camera/camera.h"
#include "core/texture.h"
#include "core/scene/scene.h"

//#define MAC_CLION
#define VSTUDIO

#ifdef MAC_CLION
#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"
#endif

#ifdef VSTUDIO
// Note: install imgui with:
//     ./vcpkg.exe install imgui[glfw-binding,opengl3-binding]
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#endif

static glm::ivec2 g_screensize(1920, 1080);
GLFWwindow* g_window;

float g_fov = 45.0f;
float g_near = 0.1f;
float g_far = 100.0f;

float g_cameraSpeed = 5.0f;

double currentTime = glfwGetTime();
double finishFrameTime = 0.0;
float g_deltaTime = 0.0f;

static core::camera::camera g_camera(
    glm::vec3(0.0f, 0.0f, 10.0f),
    glm::vec3(0.0f, 0.0f, 0.0f),
    glm::vec3(0.0f, 1.0f, 0.0f),
    g_fov, g_near, g_far,
    g_screensize.x, g_screensize.y
    );

GLenum drawMode = GL_TRIANGLES;

void ImGuiLogic() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    ImGui::Begin("Debug Window");
    ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
    ImGui::Text("Delta time: %.2f ms", g_deltaTime * 1000.0f);

    if (ImGui::Button("view triangles", ImVec2(100, 40))) drawMode = GL_TRIANGLES;
    ImGui::SameLine();
    if (ImGui::Button("view lines", ImVec2(100, 40))) drawMode = GL_LINES;

    ImGui::End();
}

static double g_lastX = 0.0, g_lastY = 0.0;
static float  g_mouseSensitivity = 0.1f;
static void cameraControls() {
    // camera Rotation
    double x, y;
    glfwGetCursorPos(g_window, &x, &y);
    auto dx = static_cast<float>(x - g_lastX);
    auto dy = static_cast<float>(g_lastY - y);
    g_lastX = x;
    g_lastY = y;

    g_camera.Rotate(dx * g_mouseSensitivity, dy * g_mouseSensitivity);

    // camera Movement
    glm::vec3 direction(0.0f);
    if (glfwGetKey(g_window, GLFW_KEY_W) == GLFW_PRESS) direction += glm::vec3( 0, 0, 1);
    if (glfwGetKey(g_window, GLFW_KEY_A) == GLFW_PRESS) direction += glm::vec3( -1, 0, 0);
    if (glfwGetKey(g_window, GLFW_KEY_S) == GLFW_PRESS) direction += glm::vec3( 0, 0, -1);
    if (glfwGetKey(g_window, GLFW_KEY_D) == GLFW_PRESS) direction += glm::vec3( 1, 0, 0);
    if (glfwGetKey(g_window, GLFW_KEY_E) == GLFW_PRESS) direction += glm::vec3( 0, 1, 0);
    if (glfwGetKey(g_window, GLFW_KEY_Q) == GLFW_PRESS) direction += glm::vec3( 0, -1, 0);

    float cameraSpeed = g_cameraSpeed;
    if (glfwGetKey(g_window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) cameraSpeed *= 2;

    // only move camera if we have a direction to move to as recalculating matrix is expensive
    if (glm::length(direction) > 0.0f) {
        g_camera.Translate(direction, cameraSpeed * g_deltaTime);
    }
}

bool g_rightMouseHeld = false;
void processInput() {
    if (glfwGetKey(g_window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(g_window, true);

    if (glfwGetMouseButton(g_window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS) {
        if (!g_rightMouseHeld) {
            g_rightMouseHeld = true;
            glfwGetCursorPos(g_window, &g_lastX, &g_lastY);
            glfwSetInputMode(g_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        }
        cameraControls();
    }
    else {
        g_rightMouseHeld = false;
        glfwSetInputMode(g_window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }
}

void framebufferSizeCallback(GLFWwindow *window, int width, int height) {
    g_screensize = glm::ivec2(width, height);
    glViewport(0, 0, width, height);
}



int initialize() {
    glfwInit();
    glfwWindowHint(GLFW_SAMPLES, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    g_window = glfwCreateWindow(
            g_screensize.x,
            g_screensize.y,
            "LearnOpenGL",
            NULL, NULL
            );

    if (g_window == NULL) {
        printf("Failed to create GLFW window\n");
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(g_window);
    glfwSetFramebufferSizeCallback(g_window, framebufferSizeCallback);

    if (!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress)) {
        printf("Failed to initialize GLAD\n");
        return -1;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    //Setup platforms
    ImGui_ImplGlfw_InitForOpenGL(g_window, true);
    ImGui_ImplOpenGL3_Init("#version 400");

    glEnable(GL_DEPTH_TEST);
    glFrontFace(GL_CCW);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    return 0;
}

int main() {
    if (initialize() == -1) {
        printf("Failed to initialize main\n");
        return -1;
    }

    auto activeScene = std::make_unique<core::scene::scene>("first");

    currentTime = glfwGetTime();

    while (!glfwWindowShouldClose(g_window)) {
        ImGuiLogic();
        processInput();

        activeScene->update(g_deltaTime);
        activeScene->render(g_camera.GetPVMatrix(), drawMode);

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(g_window);
        glfwPollEvents();

        finishFrameTime = glfwGetTime();
        g_deltaTime = static_cast<float>(finishFrameTime - currentTime);
        currentTime = finishFrameTime;
    }

    activeScene.reset();

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwTerminate();
    return 0;
}