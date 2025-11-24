#!/bin/bash

# Cryptography & Hashing Educational Tool - Build Script
# Cross-platform build script for the GUI application

set -e  # Exit on any error

echo "=== Cryptography & Hashing Educational Tool Build Script ==="
echo

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Function to print colored output
print_status() {
    echo -e "${GREEN}[INFO]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# Check for required tools
check_requirements() {
    print_status "Checking build requirements..."
    
    # Check CMake
    if ! command -v cmake &> /dev/null; then
        print_error "CMake is not installed. Please install CMake 3.16 or higher."
        exit 1
    fi
    
    # Check C++ compiler
    if ! command -v g++ &> /dev/null && ! command -v clang++ &> /dev/null; then
        print_error "No C++ compiler found. Please install GCC or Clang."
        exit 1
    fi
    
    # Check for GLFW
    if ! pkg-config --exists glfw3; then
        print_warning "GLFW3 not found via pkg-config. Build may fail."
        print_warning "Install GLFW3: sudo apt-get install libglfw3-dev (Ubuntu/Debian)"
        print_warning "                    sudo yum install glfw-devel (Fedora/RHEL)"
        print_warning "                    brew install glfw (macOS)"
    fi
    
    print_status "Requirements check completed."
}

# Download ImGui if not present
setup_imgui() {
    print_status "Setting up Dear ImGui..."
    
    if [ ! -d "external/imgui" ]; then
        print_status "Downloading Dear ImGui..."
        mkdir -p external
        cd external
        
        # Clone ImGui
        git clone https://github.com/ocornut/imgui.git imgui
        
        cd ..
        print_status "Dear ImGui downloaded successfully."
    else
        print_status "Dear ImGui already present."
    fi
}

# Create build directory
setup_build() {
    print_status "Setting up build directory..."
    
    if [ ! -d "build" ]; then
        mkdir build
        print_status "Build directory created."
    else
        print_status "Build directory already exists."
    fi
}

# Configure with CMake
configure_cmake() {
    print_status "Configuring with CMake..."
    
    cd build
    
    # Detect compiler and set appropriate flags
    if command -v clang++ &> /dev/null; then
        CMAKE_CXX_COMPILER="clang++"
        CMAKE_C_COMPILER="clang"
    else
        CMAKE_CXX_COMPILER="g++"
        CMAKE_C_COMPILER="gcc"
    fi
    
    # Configure
    cmake .. \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER} \
        -DCMAKE_C_COMPILER=${CMAKE_C_COMPILER} \
        -DCMAKE_CXX_STANDARD=20 \
        -DCMAKE_CXX_STANDARD_REQUIRED=ON
    
    cd ..
    print_status "CMake configuration completed."
}

# Build the project
build_project() {
    print_status "Building project..."
    
    cd build
    
    # Determine number of cores for parallel build
    if [[ "$OSTYPE" == "linux-gnu"* ]]; then
        CORES=$(nproc)
    elif [[ "$OSTYPE" == "darwin"* ]]; then
        CORES=$(sysctl -n hw.ncpu)
    else
        CORES=4
    fi
    
    # Build
    make -j${CORES}
    
    cd ..
    print_status "Build completed successfully."
}

# Run tests
run_tests() {
    print_status "Running tests..."
    
    cd build
    
    # Run visualizer tests
    if [ -f "test_visualizers" ]; then
        print_status "Running visualizer tests..."
        ./test_visualizers
    else
        print_warning "Visualizer tests not found."
    fi
    
    # Run SHA-256 tests
    if [ -f "test_sha256" ]; then
        print_status "Running SHA-256 tests..."
        ./test_sha256
    else
        print_warning "SHA-256 tests not found."
    fi
    
    cd ..
    print_status "Tests completed."
}

# Main build process
main() {
    echo "Starting build process..."
    
    check_requirements
    setup_imgui
    setup_build
    configure_cmake
    build_project
    run_tests
    
    echo
    print_status "Build process completed successfully!"
    echo
    echo "To run the GUI application:"
    echo "  ./build/crypto-gui"
    echo
    echo "To run the CLI application:"
    echo "  ./build/crypto-cli --help"
    echo
    echo "For more information, see README.md"
}

# Handle command line arguments
case "${1:-}" in
    "clean")
        print_status "Cleaning build directory..."
        rm -rf build
        print_status "Clean completed."
        ;;
    "test")
        run_tests
        ;;
    "help"|"-h"|"--help")
        echo "Usage: $0 [clean|test|help]"
        echo
        echo "Commands:"
        echo "  clean    Remove build directory"
        echo "  test     Run tests only"
        echo "  help     Show this help message"
        echo "  (no arg) Full build process"
        ;;
    *)
        main
        ;;
esac