cmake_minimum_required(VERSION 3.16)
project(CryptoTools VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Platform-specific settings
if(WIN32)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -static")
    add_definitions(-D_WIN32_WINNT=0x0601)
endif()

# Security flags
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic -O2")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fstack-protector-strong -D_FORTIFY_SOURCE=2")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -fsanitize=address,undefined")
elseif(CMAKE_CXX_COMPILER_ID MATCHES "MSVC")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4 /O2")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /GS /DYNAMICBASE /NXCOMPAT")
endif()

# Find required packages
find_package(PkgConfig REQUIRED)
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

# Find LibreSSL (optional for advanced crypto features)
pkg_check_modules(LIBRESSL libtls-18 libcrypto-18)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
if(LIBRESSL_FOUND)
    include_directories(${LIBRESSL_INCLUDE_DIRS})
endif()

# ImGui setup - we'll use a local copy for educational purposes
set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/external/imgui)
if(EXISTS ${IMGUI_DIR})
    include_directories(${IMGUI_DIR})
    include_directories(${IMGUI_DIR}/backends)
endif()

# Core library sources
set(CORE_SOURCES
    src/sha256.cpp
    src/aes_gcm.cpp
    src/utils.cpp
    src/hash_visualizer.cpp
    src/sha256_visualizer.cpp
    src/md5_visualizer.cpp
)

# CLI application sources
set(CLI_SOURCES
    src/crypto_cli.cpp
)

# GUI application sources
set(GUI_SOURCES
    src/crypto_gui.cpp
)

# ImGui sources (if available)
if(EXISTS ${IMGUI_DIR})
    set(IMGUI_SOURCES
        ${IMGUI_DIR}/imgui.cpp
        ${IMGUI_DIR}/imgui_demo.cpp
        ${IMGUI_DIR}/imgui_draw.cpp
        ${IMGUI_DIR}/imgui_tables.cpp
        ${IMGUI_DIR}/imgui_widgets.cpp
        ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
        ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
    )
endif()

# Core library
add_library(crypto_core STATIC ${CORE_SOURCES})
if(LIBRESSL_FOUND)
    target_link_libraries(crypto_core ${LIBRESSL_LIBRARIES})
    target_compile_options(crypto_core PRIVATE ${LIBRESSL_CFLAGS_OTHER})
endif()

# CLI executable
add_executable(crypto-cli ${CLI_SOURCES})
target_link_libraries(crypto-cli crypto_core)
if(LIBRESSL_FOUND)
    target_link_libraries(crypto-cli ${LIBRESSL_LIBRARIES})
    target_compile_options(crypto-cli PRIVATE ${LIBRESSL_CFLAGS_OTHER})
endif()

# GUI executable (if ImGui is available)
if(EXISTS ${IMGUI_DIR} AND glfw3_FOUND AND OPENGL_FOUND)
    add_executable(crypto-gui ${GUI_SOURCES} ${IMGUI_SOURCES})
    target_link_libraries(crypto-gui crypto_core glfw OpenGL::GL)
    if(LIBRESSL_FOUND)
        target_link_libraries(crypto-gui ${LIBRESSL_LIBRARIES})
        target_compile_options(crypto-gui PRIVATE ${LIBRESSL_CFLAGS_OTHER})
    endif()
    
    # Copy ImGui backends headers
    file(COPY ${IMGUI_DIR}/backends DESTINATION ${CMAKE_BINARY_DIR}/include)
endif()

# Unit tests
enable_testing()
add_executable(test_sha256 tests/test_sha256.cpp)
target_link_libraries(test_sha256 crypto_core)
if(LIBRESSL_FOUND)
    target_link_libraries(test_sha256 ${LIBRESSL_LIBRARIES})
endif()
add_test(NAME SHA256Tests COMMAND test_sha256)

add_executable(test_aes_gcm tests/test_aes_gcm.cpp)
target_link_libraries(test_aes_gcm crypto_core)
if(LIBRESSL_FOUND)
    target_link_libraries(test_aes_gcm ${LIBRESSL_LIBRARIES})
endif()
add_test(NAME AESGCMTests COMMAND test_aes_gcm)

# Test visualizers
add_executable(test_visualizers tests/test_visualizers.cpp)
target_link_libraries(test_visualizers crypto_core)
add_test(NAME VisualizerTests COMMAND test_visualizers)

# Fuzzing harness
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_executable(fuzz_crypto tests/fuzz_crypto.cpp)
    target_compile_options(fuzz_crypto PRIVATE -fsanitize=fuzzer,address)
    target_link_options(fuzz_crypto PRIVATE -fsanitize=fuzzer,address)
    target_link_libraries(fuzz_crypto crypto_core)
    if(LIBRESSL_FOUND)
        target_link_libraries(fuzz_crypto ${LIBRESSL_LIBRARIES})
    endif()
endif()

# Installation
install(TARGETS crypto-cli DESTINATION bin)
if(TARGET crypto-gui)
    install(TARGETS crypto-gui DESTINATION bin)
endif()
install(FILES README.md DESTINATION share/doc/crypto-tools)
install(DIRECTORY include/ DESTINATION include/crypto-tools)