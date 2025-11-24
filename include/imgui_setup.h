#ifndef IMGUI_SETUP_H
#define IMGUI_SETUP_H

// ImGui setup configuration
#define IMGUI_DISABLE_OBSOLETE_FUNCTIONS
#define IMGUI_DISABLE_WIN32_DEFAULT_IME_FUNCTIONS
#define IMGUI_DISABLE_WIN32_DEFAULT_CLIPBOARD_FUNCTIONS
#define IMGUI_DISABLE_WIN32_DEFAULT_FILE_FUNCTIONS

// Enable educational features
#define IMGUI_ENABLE_FREETYPE
#define IMGUI_USE_WCHAR32

// Cross-platform includes
#ifdef _WIN32
    #include <windows.h>
    #include <GL/gl.h>
    #define GLFW_EXPOSE_NATIVE_WIN32
    #define GLFW_EXPOSE_NATIVE_WGL
#elif defined(__APPLE__)
    #include <OpenGL/gl.h>
    #define GLFW_EXPOSE_NATIVE_COCOA
    #define GLFW_EXPOSE_NATIVE_NSGL
#else
    #include <GL/gl.h>
    #define GLFW_EXPOSE_NATIVE_X11
    #define GLFW_EXPOSE_NATIVE_GLX
#endif

#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>

// Dear ImGui includes
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

// ImGui extensions for educational visualization
namespace ImGui {
    // Custom widgets for cryptographic visualization
    void TextHex(const char* label, const uint8_t* data, size_t length);
    void TextBinary(const char* label, uint32_t value);
    void PlotRegisterHistory(const char* label, const uint32_t* values, int count, int highlight_index = -1);
    void AnimationProgressBar(const char* label, float fraction, const char* overlay = nullptr);
}

#endif // IMGUI_SETUP_H