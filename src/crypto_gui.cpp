#include "imgui_setup.h"
#include "hash_visualizer.h"
#include <iostream>
#include <fstream>
#include <thread>
#include <atomic>
#include <mutex>

// Global state for the application
struct AppState {
    std::unique_ptr<HashVisualizer> visualizer;
    std::string input_text;
    std::string output_hash;
    std::string selected_algorithm = "SHA-256";
    bool is_computing = false;
    bool animation_paused = true;
    int current_step = 0;
    int animation_speed = 100; // milliseconds
    std::vector<std::string> log_entries;
    std::mutex log_mutex;
    
    // Visualization settings
    bool show_binary = false;
    bool show_hex = true;
    bool show_registers = true;
    bool show_message_schedule = true;
    bool auto_scroll_log = true;
    
    AppState() {
        visualizer = std::make_unique<SHA256Visualizer>();
    }
};

static AppState g_app_state;

// ImGui custom widgets implementation
namespace ImGui {
    void TextHex(const char* label, const uint8_t* data, size_t length) {
        ImGui::Text("%s: ", label);
        ImGui::SameLine();
        
        std::stringstream ss;
        ss << std::hex << std::setfill('0');
        for (size_t i = 0; i < length; ++i) {
            ss << std::setw(2) << static_cast<int>(data[i]);
            if ((i + 1) % 4 == 0 && i < length - 1) {
                ss << " ";
            }
        }
        
        ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "%s", ss.str().c_str());
    }
    
    void TextBinary(const char* label, uint32_t value) {
        ImGui::Text("%s: ", label);
        ImGui::SameLine();
        
        std::string binary;
        for (int i = 31; i >= 0; --i) {
            binary += ((value >> i) & 1) ? '1' : '0';
            if (i % 8 == 0 && i > 0) binary += ' ';
        }
        
        ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.0f, 1.0f), "%s", binary.c_str());
    }
    
    void PlotRegisterHistory(const char* label, const uint32_t* values, int count, int highlight_index) {
        ImGui::Text("%s:", label);
        
        for (int i = 0; i < count; ++i) {
            ImGui::PushID(i);
            
            if (highlight_index == i) {
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 0.0f, 1.0f));
            }
            
            std::stringstream ss;
            ss << "R" << i << ": 0x" << std::hex << std::setfill('0') << std::setw(8) << values[i];
            ImGui::Text("%s", ss.str().c_str());
            
            if (highlight_index == i) {
                ImGui::PopStyleColor();
            }
            
            ImGui::PopID();
        }
    }
    
    void AnimationProgressBar(const char* label, float fraction, const char* overlay) {
        ImGui::Text("%s:", label);
        ImGui::ProgressBar(fraction, ImVec2(-1, 0), overlay);
    }
}

// GUI helper functions
void AddLogEntry(const std::string& entry) {
    std::lock_guard<std::mutex> lock(g_app_state.log_mutex);
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t), "%H:%M:%S") << " - " << entry;
    g_app_state.log_entries.push_back(ss.str());
}

void ClearLog() {
    std::lock_guard<std::mutex> lock(g_app_state.log_mutex);
    g_app_state.log_entries.clear();
}

void ComputeHash() {
    if (g_app_state.input_text.empty()) {
        AddLogEntry("Error: Input text is empty");
        return;
    }
    
    g_app_state.is_computing = true;
    g_app_state.current_step = 0;
    g_app_state.visualizer->reset_visualization();
    
    AddLogEntry("Starting hash computation with " + g_app_state.selected_algorithm);
    
    // Set up step callback for real-time updates
    g_app_state.visualizer->set_step_callback([](const HashStep& step) {
        std::stringstream ss;
        ss << "Step " << step.round << ": " << step.operation << " - " << step.description;
        AddLogEntry(ss.str());
    });
    
    // Perform the hash computation
    auto result = g_app_state.visualizer->hash(g_app_state.input_text);
    
    // Convert result to hex string
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for (uint8_t byte : result) {
        ss << std::setw(2) << static_cast<int>(byte);
    }
    g_app_state.output_hash = ss.str();
    
    AddLogEntry("Hash computation complete: " + g_app_state.output_hash);
    g_app_state.is_computing = false;
}

void DrawMainMenuBar() {
    if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("Export Log", "Ctrl+E")) {
                // Export functionality will be implemented
                AddLogEntry("Export functionality not yet implemented");
            }
            if (ImGui::MenuItem("Exit", "Alt+F4")) {
                // Exit functionality will be handled by main loop
            }
            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("View")) {
            ImGui::MenuItem("Show Binary", nullptr, &g_app_state.show_binary);
            ImGui::MenuItem("Show Hex", nullptr, &g_app_state.show_hex);
            ImGui::MenuItem("Show Registers", nullptr, &g_app_state.show_registers);
            ImGui::MenuItem("Show Message Schedule", nullptr, &g_app_state.show_message_schedule);
            ImGui::Separator();
            ImGui::MenuItem("Auto-scroll Log", nullptr, &g_app_state.auto_scroll_log);
            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("Help")) {
            if (ImGui::MenuItem("About")) {
                // About dialog will be shown
            }
            ImGui::EndMenu();
        }
        
        ImGui::EndMainMenuBar();
    }
}

void DrawInputPanel() {
    ImGui::Begin("Input");
    
    ImGui::Text("Algorithm:");
    ImGui::SameLine();
    if (ImGui::Combo("##algorithm", &g_app_state.selected_algorithm, "SHA-256\0MD5\0")) {
        // Switch algorithm
        if (g_app_state.selected_algorithm == "SHA-256") {
            g_app_state.visualizer = std::make_unique<SHA256Visualizer>();
        } else {
            g_app_state.visualizer = std::make_unique<MD5Visualizer>();
        }
        AddLogEntry("Switched to " + g_app_state.selected_algorithm);
    }
    
    ImGui::Separator();
    
    ImGui::Text("Input Text:");
    static char input_buffer[1024] = "";
    if (ImGui::InputTextMultiline("##input", input_buffer, sizeof(input_buffer), 
                                  ImVec2(-1, 100), ImGuiInputTextFlags_EnterReturnsTrue)) {
        g_app_state.input_text = std::string(input_buffer);
    }
    
    ImGui::Separator();
    
    if (ImGui::Button("Compute Hash")) {
        g_app_state.input_text = std::string(input_buffer);
        std::thread(ComputeHash).detach();
    }
    
    ImGui::SameLine();
    if (ImGui::Button("Clear")) {
        memset(input_buffer, 0, sizeof(input_buffer));
        g_app_state.input_text.clear();
        g_app_state.output_hash.clear();
        g_app_state.visualizer->reset_visualization();
        g_app_state.current_step = 0;
        ClearLog();
    }
    
    ImGui::End();
}

void DrawOutputPanel() {
    ImGui::Begin("Output");
    
    ImGui::Text("Hash Result:");
    if (!g_app_state.output_hash.empty()) {
        ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "%s", g_app_state.output_hash.c_str());
    } else {
        ImGui::Text("No hash computed yet");
    }
    
    ImGui::Separator();
    
    ImGui::Text("Animation Controls:");
    
    if (g_app_state.is_computing) {
        ImGui::Text("Computing...");
    } else {
        if (ImGui::Button(g_app_state.animation_paused ? "Play" : "Pause")) {
            g_app_state.animation_paused = !g_app_state.animation_paused;
            if (g_app_state.animation_paused) {
                g_app_state.visualizer->pause_animation();
            } else {
                g_app_state.visualizer->play_animation();
            }
        }
        
        ImGui::SameLine();
        if (ImGui::Button("Step Forward")) {
            g_app_state.visualizer->step_forward();
            g_app_state.current_step = g_app_state.visualizer->get_current_step_index();
        }
        
        ImGui::SameLine();
        if (ImGui::Button("Step Back")) {
            g_app_state.visualizer->step_backward();
            g_app_state.current_step = g_app_state.visualizer->get_current_step_index();
        }
        
        ImGui::SameLine();
        if (ImGui::Button("Reset")) {
            g_app_state.visualizer->reset_visualization();
            g_app_state.current_step = 0;
        }
    }
    
    // Animation progress
    int total_steps = g_app_state.visualizer->get_total_steps();
    if (total_steps > 0) {
        float progress = static_cast<float>(g_app_state.current_step) / total_steps;
        ImGui::ProgressBar(progress, ImVec2(-1, 0), 
                          std::to_string(g_app_state.current_step) + "/" + std::to_string(total_steps).c_str());
    }
    
    // Animation speed control
    ImGui::SliderInt("Speed (ms)", &g_app_state.animation_speed, 10, 1000);
    g_app_state.visualizer->set_animation_speed(g_app_state.animation_speed);
    
    ImGui::End();
}

void DrawVisualizationPanel() {
    ImGui::Begin("Visualization");
    
    const HashStep* current_step = g_app_state.visualizer->get_current_step();
    if (current_step) {
        ImGui::Text("Current Step: %d - %s", current_step->round, current_step->operation.c_str());
        ImGui::Text("Description: %s", current_step->description.c_str());
        
        ImGui::Separator();
        
        if (g_app_state.show_registers) {
            ImGui::Text("Register States:");
            for (int i = 0; i < 8; ++i) {
                std::stringstream reg_name;
                reg_name << "R" << i;
                
                if (g_app_state.show_hex) {
                    ImGui::TextHex(reg_name.str().c_str(), 
                                 reinterpret_cast<const uint8_t*>(&current_step->registers[i]), 4);
                }
                
                if (g_app_state.show_binary) {
                    ImGui::TextBinary(reg_name.str().c_str(), current_step->registers[i]);
                }
            }
        }
        
        if (g_app_state.show_message_schedule && !current_step->message_schedule.empty()) {
            ImGui::Separator();
            ImGui::Text("Message Schedule:");
            for (size_t i = 0; i < std::min(current_step->message_schedule.size(), size_t(4)); ++i) {
                std::stringstream msg_name;
                msg_name << "W[" << i << "]";
                ImGui::TextHex(msg_name.str().c_str(), 
                             reinterpret_cast<const uint8_t*>(&current_step->message_schedule[i]), 4);
            }
        }
    } else {
        ImGui::Text("No visualization data available");
        ImGui::Text("Compute a hash to see the step-by-step process");
    }
    
    ImGui::End();
}

void DrawLogPanel() {
    ImGui::Begin("Log");
    
    // Clear log button
    if (ImGui::Button("Clear Log")) {
        ClearLog();
    }
    
    ImGui::SameLine();
    ImGui::Checkbox("Auto-scroll", &g_app_state.auto_scroll_log);
    
    ImGui::Separator();
    
    // Log display
    ImGui::BeginChild("LogScroll", ImVec2(0, 0), false, ImGuiWindowFlags_HorizontalScrollbar);
    
    {
        std::lock_guard<std::mutex> lock(g_app_state.log_mutex);
        for (const auto& entry : g_app_state.log_entries) {
            ImGui::TextUnformatted(entry.c_str());
        }
    }
    
    if (g_app_state.auto_scroll_log && ImGui::GetScrollY() >= ImGui::GetScrollMaxY()) {
        ImGui::SetScrollHereY(1.0f);
    }
    
    ImGui::EndChild();
    ImGui::End();
}

// Main rendering function
void RenderGUI() {
    // Create docking space
    ImGui::DockSpaceOverViewport(ImGui::GetMainViewport());
    
    DrawMainMenuBar();
    DrawInputPanel();
    DrawOutputPanel();
    DrawVisualizationPanel();
    DrawLogPanel();
}

// GLFW callbacks
void glfw_error_callback(int error, const char* description) {
    fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}

void glfw_key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (action == GLFW_PRESS) {
        switch (key) {
            case GLFW_KEY_ESCAPE:
                glfwSetWindowShouldClose(window, GLFW_TRUE);
                break;
            case GLFW_KEY_E:
                if (mods & GLFW_MOD_CONTROL) {
                    // Export functionality
                    AddLogEntry("Export functionality not yet implemented");
                }
                break;
        }
    }
}

// Main function
int main(int argc, char** argv) {
    // Initialize GLFW
    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit()) {
        return 1;
    }
    
    // GL 3.0 + GLSL 130
    const char* glsl_version = "#version 130";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    
    // Create window with graphics context
    GLFWwindow* window = glfwCreateWindow(1280, 720, "Cryptography & Hashing Educational Tool", nullptr, nullptr);
    if (window == nullptr) {
        return 1;
    }
    
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // Enable vsync
    glfwSetKeyCallback(window, glfw_key_callback);
    
    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
    
    // Setup Dear ImGui style
    ImGui::StyleColorsDark();
    
    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);
    
    // Load default font
    io.Fonts->AddFontDefault();
    
    // Main loop
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        
        // Start the Dear ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        
        // Render GUI
        RenderGUI();
        
        // Rendering
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.45f, 0.55f, 0.60f, 1.00f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        
        // Update and Render additional Platform Windows
        if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
            GLFWwindow* backup_current_context = glfwGetCurrentContext();
            ImGui::UpdatePlatformWindows();
            ImGui::RenderPlatformWindowsDefault();
            glfwMakeContextCurrent(backup_current_context);
        }
        
        glfwSwapBuffers(window);
    }
    
    // Cleanup
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    
    glfwDestroyWindow(window);
    glfwTerminate();
    
    return 0;
}