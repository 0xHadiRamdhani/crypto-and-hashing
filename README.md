# Cryptography & Hashing Educational Tool

A comprehensive desktop GUI application for visualizing and understanding cryptographic hashing algorithms (SHA-256 and MD5) through step-by-step animation and detailed logging. Built with C++20 and Dear ImGui for cross-platform compatibility.

## Features

### Educational Visualization
- **Step-by-step animation** of SHA-256 and MD5 compression rounds
- **Real-time register state visualization** with binary and hexadecimal displays
- **Message schedule visualization** showing intermediate computations
- **Detailed operation logging** with timestamps and descriptions
- **Interactive controls** for play, pause, step-forward, step-backward, and reset

### Technical Implementation
- **Pure C++20 implementation** without external crypto libraries
- **Cross-platform support** (Windows, Linux, macOS)
- **Responsive UI** that remains interactive during computation
- **Export functionality** for detailed process logs in JSON format
- **Comprehensive test suite** with edge case coverage

### User Interface
- **Modern Dear ImGui interface** with docking support
- **Multiple visualization panels**:
  - Input panel for text entry and algorithm selection
  - Output panel showing hash results and animation controls
  - Visualization panel with register states and message schedules
  - Log panel with real-time operation tracking
- **Customizable display options** (binary/hex views, register visibility)
- **Keyboard shortcuts** for common operations

## Building from Source

### Prerequisites

#### All Platforms
- CMake 3.16 or higher
- C++20 compatible compiler (GCC 10+, Clang 12+, MSVC 2019+)
- Git

#### Platform Specific
- **Windows**: Visual Studio 2019 or later, or MinGW-w64
- **Linux**: GCC 10+ or Clang 12+, development packages for OpenGL and GLFW
- **macOS**: Xcode 12+, Homebrew for dependencies

### Dependencies

The project uses the following dependencies:
- **Dear ImGui**: Single-header immediate-mode GUI library (included)
- **GLFW 3.3+**: Window and input management
- **OpenGL 3.0+**: Graphics rendering
- **LibreSSL** (optional): For advanced cryptographic features

### Build Instructions

1. **Clone the repository**:
   ```bash
   git clone <repository-url>
   cd crypto-and-hashing
   ```

2. **Install Dear ImGui** (if not included):
   ```bash
   mkdir -p external
   cd external
   git clone https://github.com/ocornut/imgui.git
   cd ..
   ```

3. **Create build directory**:
   ```bash
   mkdir build
   cd build
   ```

4. **Configure with CMake**:
   ```bash
   # For Linux/macOS
   cmake .. -DCMAKE_BUILD_TYPE=Release
   
   # For Windows (Visual Studio)
   cmake .. -G "Visual Studio 16 2019" -A x64
   
   # For Windows (MinGW)
   cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
   ```

5. **Build the project**:
   ```bash
   # For Linux/macOS
   make -j$(nproc)
   
   # For Windows (Visual Studio)
   cmake --build . --config Release
   
   # For Windows (MinGW)
   mingw32-make -j%NUMBER_OF_PROCESSORS%
   ```

6. **Run the application**:
   ```bash
   # GUI application
   ./crypto-gui
   
   # CLI application
   ./crypto-cli
   ```

## Usage Guide

### GUI Application

1. **Launch the application**:
   ```bash
   ./crypto-gui
   ```

2. **Select algorithm**: Choose between SHA-256 and MD5 from the dropdown

3. **Enter input text**: Type your text in the input panel

4. **Compute hash**: Click "Compute Hash" or press Enter

5. **Watch the visualization**:
   - The algorithm will show each compression round
   - Register states update in real-time
   - Message schedule shows intermediate values
   - Detailed logs appear in the log panel

6. **Control animation**:
   - **Play/Pause**: Start or stop the animation
   - **Step Forward/Back**: Navigate through individual steps
   - **Reset**: Return to initial state
   - **Speed Control**: Adjust animation delay (10-1000ms)

7. **Export results**: Use Ctrl+E to export the complete process log

### CLI Application

```bash
# Basic usage
./crypto-cli --algorithm sha256 --input "Hello World"

# Hash a file
./crypto-cli --algorithm md5 --file document.pdf

# Generate secure random key
./crypto-cli --generate-key --length 32

# Encrypt a file
./crypto-cli --encrypt --input secret.txt --output secret.enc --key mypassword

# Decrypt a file
./crypto-cli --decrypt --input secret.enc --output secret.txt --key mypassword
```

## Educational Value

### Understanding Hash Algorithms

This tool helps students and developers understand:

1. **SHA-256 Algorithm**:
   - 64-round compression function
   - Message schedule generation
   - Working variable updates (a-h)
   - Constants (K values) usage
   - Bitwise operations (ROT, SHR, XOR, etc.)

2. **MD5 Algorithm**:
   - 4-round compression (16 steps each)
   - Different logical functions (F, G, H, I)
   - Rotation amounts (S values)
   - Little-endian byte ordering

3. **Cryptographic Concepts**:
   - One-way function properties
   - Avalanche effect demonstration
   - Padding schemes
   - Message length encoding

### Learning Path

1. **Start with simple inputs**: "a", "abc", "123"
2. **Observe register changes**: Watch how small input changes affect output
3. **Study compression rounds**: Understand how each round transforms the state
4. **Analyze message schedule**: See how input blocks are expanded
5. **Compare algorithms**: Run same input through SHA-256 and MD5
6. **Export and analyze**: Save detailed logs for offline study

## Architecture

### Core Components

```
crypto-and-hashing/
├── include/                    # Header files
│   ├── hash_visualizer.h      # Base visualizer interface
│   ├── imgui_setup.h          # ImGui configuration
│   ├── sha256.h              # Standard SHA-256 implementation
│   ├── utils.h               # Utility functions
│   └── aes_gcm.h             # AES-GCM implementation
├── src/                       # Implementation files
│   ├── hash_visualizer.cpp   # Base visualizer implementation
│   ├── sha256_visualizer.cpp # SHA-256 with visualization
│   ├── md5_visualizer.cpp    # MD5 with visualization
│   ├── crypto_gui.cpp        # Main GUI application
│   ├── crypto_cli.cpp        # CLI application
│   ├── sha256.cpp            # Standard SHA-256
│   ├── utils.cpp             # Utilities
│   └── aes_gcm.cpp           # AES-GCM
├── tests/                     # Test suite
│   ├── test_visualizers.cpp  # Visualizer tests
│   ├── test_sha256.cpp       # SHA-256 tests
│   └── test_aes_gcm.cpp      # AES-GCM tests
└── external/                  # External dependencies
    └── imgui/                # Dear ImGui library
```

### Design Patterns

- **Strategy Pattern**: Different hash algorithms implement common interface
- **Observer Pattern**: Step callbacks for real-time updates
- **Factory Pattern**: Algorithm selection and instantiation
- **Template Method**: Base visualizer defines common workflow

## Performance

### Optimization Features

- **Non-blocking computation**: UI remains responsive during hash calculation
- **Efficient memory usage**: Minimal allocations during visualization
- **Thread-safe logging**: Concurrent log updates without blocking
- **Lazy evaluation**: Steps computed only when needed for display

### Benchmarks

Typical performance on modern hardware:
- **SHA-256**: ~1000 steps/second for educational visualization
- **MD5**: ~1500 steps/second for educational visualization
- **Memory usage**: <50MB for typical educational sessions
- **Startup time**: <1 second on SSD

## Contributing

### Development Setup

1. **Fork the repository**
2. **Create feature branch**: `git checkout -b feature/amazing-feature`
3. **Make changes**: Follow existing code style and patterns
4. **Add tests**: Ensure new features have comprehensive test coverage
5. **Run tests**: `make test` or `ctest`
6. **Commit changes**: `git commit -m 'Add amazing feature'`
7. **Push to branch**: `git push origin feature/amazing-feature`
8. **Open Pull Request**: Describe changes and testing performed

### Code Style

- **C++20 standard**: Use modern C++ features appropriately
- **Naming conventions**: PascalCase for classes, camelCase for functions
- **Documentation**: Comment complex algorithms and educational aspects
- **Error handling**: Use exceptions for exceptional cases
- **Memory management**: RAII and smart pointers preferred

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## Acknowledgments

- **Dear ImGui**: Omar Cornut and contributors for the excellent GUI library
- **Cryptographic community**: For educational resources and algorithm specifications
- **Open source contributors**: For testing, bug reports, and improvements

## Support

For issues, questions, or contributions:
- **GitHub Issues**: Report bugs and request features
- **Discussions**: Ask questions and share educational experiences
- **Wiki**: Contribute to documentation and tutorials

---

**Happy Learning!** 🎓 Explore the fascinating world of cryptographic hashing through interactive visualization and hands-on experimentation.