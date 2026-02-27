#include <vector>
#include <string>
#include <thread>
#include <atomic>
#include "api.cpp"
#include <cstdlib>
#include <stdexcept>

// ImGui Headers
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

// GLFW and OpenGL Headers
#include <GLFW/glfw3.h>

// Global list to store paths of dropped files
std::vector<std::string> dropped_files;

std::atomic<bool> is_uploading{false};
std::string status_message = "Idle";
std::string get_token() {
    const char* token = std::getenv("YANDEX_TOKEN");
    if (!token) {
        throw std::runtime_error("YANDEX_TOKEN is not set");
    }
    return token;
}
std::string oauth_token = get_token();
    

// --- 1. The Drag and Drop Callback ---
void drop_callback(GLFWwindow* window, int count, const char** paths) {
    for (int i = 0; i < count; i++) {
        dropped_files.push_back(std::string(paths[i]));
    }
}

int main() {
    // --- 2. Initialize GLFW ---
    if (!glfwInit()) return 1;

    // GL 3.3 + GLSL 130
    const char* glsl_version = "#version 130";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "Yandex Disk Uploader", nullptr, nullptr);
    if (!window) return 1;

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // Enable vsync

    // Register our drag-and-drop hook
    glfwSetDropCallback(window, drop_callback);

    // --- 3. Initialize ImGui Context ---
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGui::StyleColorsDark();

    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    // --- 4. Main Loop ---
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        // Start the ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // --- 5. Build our UI ---
        ImGui::SetNextWindowPos(ImVec2(0, 0), ImGuiCond_Always);
        ImGui::SetNextWindowSize(io.DisplaySize, ImGuiCond_Always);
        
        ImGui::Begin("Uploader Controls", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize);

        ImGui::Text("Drag and drop files here to prepare for upload.");
        ImGui::Separator();

        if (ImGui::Button("Clear List")) {
            dropped_files.clear();
        }

        ImGui::SameLine();

        if (ImGui::Button("Upload All to Yandex") && !is_uploading) {
            is_uploading = true;
            status_message = "Uploading...";

            // Start upload in a background thread
            std::thread([=]() {
                bool all_success = true;
                for (const auto& path : dropped_files) {
                    if (!UploadFile(path, oauth_token)) {
                        all_success = false;
                        break;
                    }
                }
        
                // Update UI state when finished
                status_message = all_success ? "Success!" : "Upload failed!";
                is_uploading = false;
            }).detach(); // .detach() lets the thread run independently
        }

        ImGui::Text("Status: %s", status_message.c_str());

        if (is_uploading) {
            ImGui::TextDisabled("Working... (UI is still responsive!)");
            // You could even add a spinner here
        }

        ImGui::Spacing();
        ImGui::Text("Files to upload:");
        
        // Show the list of files
        ImGui::BeginChild("FileList", ImVec2(0, 0), true);
        for (const auto& path : dropped_files) {
            ImGui::BulletText("%s", path.c_str());
        }
        ImGui::EndChild();

        ImGui::End();

        // --- 6. Rendering ---
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    // --- 7. Cleanup ---
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}