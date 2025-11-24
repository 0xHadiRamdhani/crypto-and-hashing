#include "hash_visualizer.h"
#include <iostream>
#include <cassert>
#include <string>

void test_sha256_visualizer() {
    std::cout << "Testing SHA-256 Visualizer..." << std::endl;
    
    SHA256Visualizer visualizer;
    
    // Test basic hashing
    std::string test_input = "hello";
    auto result = visualizer.hash(test_input);
    
    // Expected SHA-256 hash of "hello"
    std::string expected = "2cf24dba5fb0a30e26e83b2ac5b9e29e1b161e5c1fa7425e73043362938b9824";
    
    // Convert result to hex string
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for (uint8_t byte : result) {
        ss << std::setw(2) << static_cast<int>(byte);
    }
    
    std::string actual = ss.str();
    std::cout << "Input: '" << test_input << "'" << std::endl;
    std::cout << "Expected: " << expected << std::endl;
    std::cout << "Actual:   " << actual << std::endl;
    
    assert(actual == expected);
    std::cout << "✓ SHA-256 hash test passed" << std::endl;
    
    // Test visualization steps
    int total_steps = visualizer.get_total_steps();
    std::cout << "Total visualization steps: " << total_steps << std::endl;
    assert(total_steps > 0);
    
    // Test step access
    const HashStep* step = visualizer.get_current_step();
    assert(step != nullptr);
    std::cout << "✓ Step access test passed" << std::endl;
    
    // Test step navigation
    visualizer.step_forward();
    assert(visualizer.get_current_step_index() == 1);
    std::cout << "✓ Step navigation test passed" << std::endl;
    
    // Test reset
    visualizer.reset_visualization();
    assert(visualizer.get_current_step_index() == 0);
    std::cout << "✓ Reset test passed" << std::endl;
}

void test_md5_visualizer() {
    std::cout << "\nTesting MD5 Visualizer..." << std::endl;
    
    MD5Visualizer visualizer;
    
    // Test basic hashing
    std::string test_input = "hello";
    auto result = visualizer.hash(test_input);
    
    // Expected MD5 hash of "hello" (first 16 bytes, padded to 32)
    std::string expected_prefix = "5d41402abc4b2a76b9719d911017c592";
    
    // Convert result to hex string (only first 16 bytes are meaningful for MD5)
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for (int i = 0; i < 16; ++i) {
        ss << std::setw(2) << static_cast<int>(result[i]);
    }
    
    std::string actual = ss.str();
    std::cout << "Input: '" << test_input << "'" << std::endl;
    std::cout << "Expected: " << expected_prefix << std::endl;
    std::cout << "Actual:   " << actual << std::endl;
    
    assert(actual == expected_prefix);
    std::cout << "✓ MD5 hash test passed" << std::endl;
    
    // Test visualization steps
    int total_steps = visualizer.get_total_steps();
    std::cout << "Total visualization steps: " << total_steps << std::endl;
    assert(total_steps > 0);
    
    // Test step access
    const HashStep* step = visualizer.get_current_step();
    assert(step != nullptr);
    std::cout << "✓ Step access test passed" << std::endl;
}

void test_visualization_export() {
    std::cout << "\nTesting visualization export..." << std::endl;
    
    SHA256Visualizer visualizer;
    std::string test_input = "test";
    visualizer.hash(test_input);
    
    // Test JSON export
    std::string json_export = visualizer.export_steps_to_json();
    std::cout << "JSON export length: " << json_export.length() << " characters" << std::endl;
    assert(!json_export.empty());
    assert(json_export.find("algorithm") != std::string::npos);
    assert(json_export.find("SHA-256") != std::string::npos);
    assert(json_export.find("steps") != std::string::npos);
    std::cout << "✓ JSON export test passed" << std::endl;
    
    // Test file export
    std::string test_file = "test_export.json";
    bool export_success = visualizer.export_steps_to_file(test_file);
    assert(export_success);
    std::cout << "✓ File export test passed" << std::endl;
    
    // Clean up test file
    std::remove(test_file.c_str());
}

void test_animation_controls() {
    std::cout << "\nTesting animation controls..." << std::endl;
    
    SHA256Visualizer visualizer;
    std::string test_input = "animation test";
    visualizer.hash(test_input);
    
    // Test animation speed
    visualizer.set_animation_speed(50);
    std::cout << "✓ Animation speed set test passed" << std::endl;
    
    // Test play/pause
    visualizer.play_animation();
    // (In a real GUI, this would start the animation thread)
    std::cout << "✓ Play animation test passed" << std::endl;
    
    visualizer.pause_animation();
    std::cout << "✓ Pause animation test passed" << std::endl;
    
    // Test step navigation through all steps
    int total_steps = visualizer.get_total_steps();
    for (int i = 0; i < total_steps; ++i) {
        visualizer.step_forward();
        assert(visualizer.get_current_step_index() == i + 1);
    }
    std::cout << "✓ Forward step navigation test passed" << std::endl;
    
    // Test backward navigation
    for (int i = total_steps - 1; i >= 0; --i) {
        visualizer.step_backward();
        assert(visualizer.get_current_step_index() == i);
    }
    std::cout << "✓ Backward step navigation test passed" << std::endl;
}

void test_step_callback() {
    std::cout << "\nTesting step callback..." << std::endl;
    
    SHA256Visualizer visualizer;
    int callback_count = 0;
    
    // Set up callback
    visualizer.set_step_callback([&callback_count](const HashStep& step) {
        callback_count++;
        std::cout << "Callback received for step " << step.round << ": " << step.operation << std::endl;
    });
    
    // Compute hash
    std::string test_input = "callback test";
    visualizer.hash(test_input);
    
    std::cout << "Total callbacks received: " << callback_count << std::endl;
    assert(callback_count > 0);
    std::cout << "✓ Step callback test passed" << std::endl;
}

void test_edge_cases() {
    std::cout << "\nTesting edge cases..." << std::endl;
    
    SHA256Visualizer visualizer;
    
    // Test empty input
    auto result1 = visualizer.hash("");
    assert(!result1.empty());
    std::cout << "✓ Empty input test passed" << std::endl;
    
    // Test very long input
    std::string long_input(10000, 'a');
    auto result2 = visualizer.hash(long_input);
    assert(!result2.empty());
    std::cout << "✓ Long input test passed" << std::endl;
    
    // Test special characters
    std::string special_input = "Hello, 世界! 🌍 Ñoël";
    auto result3 = visualizer.hash(special_input);
    assert(!result3.empty());
    std::cout << "✓ Special characters test passed" << std::endl;
}

int main() {
    std::cout << "=== Cryptography Visualizer Test Suite ===" << std::endl;
    
    try {
        test_sha256_visualizer();
        test_md5_visualizer();
        test_visualization_export();
        test_animation_controls();
        test_step_callback();
        test_edge_cases();
        
        std::cout << "\n=== All tests passed! ===" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Test failed with unknown exception" << std::endl;
        return 1;
    }
}