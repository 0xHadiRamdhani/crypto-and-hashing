# Cryptography & Hashing Educational Tool - Simple Makefile
# For quick builds without CMake complexity

CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -O2 -Iinclude
LDFLAGS = 

# Core library sources
CORE_SOURCES = src/sha256.cpp src/utils.cpp src/hash_visualizer.cpp src/sha256_visualizer.cpp src/md5_visualizer.cpp

# Demo executable
DEMO_TARGET = demo
DEMO_SOURCES = examples/simple_demo.cpp $(CORE_SOURCES)

# Test executable
TEST_TARGET = test_visualizers
TEST_SOURCES = tests/test_visualizers.cpp $(CORE_SOURCES)

# Default target
all: demo

# Build demo
demo: $(DEMO_SOURCES)
	$(CXX) $(CXXFLAGS) -o $(DEMO_TARGET) $(DEMO_SOURCES) $(LDFLAGS)
	@echo "Demo built successfully! Run with: ./$(DEMO_TARGET)"

# Build tests
test: $(TEST_SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TEST_TARGET) $(TEST_SOURCES) $(LDFLAGS)
	@echo "Tests built successfully! Run with: ./$(TEST_TARGET)"

# Run tests
run-test: test
	./$(TEST_TARGET)

# Run demo
run-demo: demo
	./$(DEMO_TARGET)

# Clean build artifacts
clean:
	rm -f $(DEMO_TARGET) $(TEST_TARGET) *.o
	rm -f sha256_demo_export.json md5_demo_export.json
	rm -rf build/

# Help
help:
	@echo "Cryptography & Hashing Educational Tool - Build Options"
	@echo
	@echo "Available targets:"
	@echo "  make demo      - Build the simple demo application"
	@echo "  make test      - Build the test suite"
	@echo "  make run-demo  - Build and run the demo"
	@echo "  make run-test  - Build and run the tests"
	@echo "  make clean     - Clean build artifacts"
	@echo "  make help      - Show this help message"
	@echo
	@echo "For full GUI application, use CMake:"
	@echo "  mkdir build && cd build"
	@echo "  cmake .. && make"

.PHONY: all demo test run-test run-demo clean help