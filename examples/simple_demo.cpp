#include "hash_visualizer.h"
#include <iostream>
#include <iomanip>

int main() {
    std::cout << "=== Cryptography & Hashing Educational Tool - Simple Demo ===" << std::endl;
    std::cout << std::endl;
    
    // Test SHA-256
    std::cout << "Testing SHA-256 Visualizer:" << std::endl;
    SHA256Visualizer sha256_vis;
    
    std::string test_input = "Hello, World!";
    std::cout << "Input: '" << test_input << "'" << std::endl;
    
    auto sha256_result = sha256_vis.hash(test_input);
    
    // Convert to hex string
    std::stringstream sha256_hex;
    sha256_hex << std::hex << std::setfill('0');
    for (uint8_t byte : sha256_result) {
        sha256_hex << std::setw(2) << static_cast<int>(byte);
    }
    
    std::cout << "SHA-256 Hash: " << sha256_hex.str() << std::endl;
    std::cout << "Total steps recorded: " << sha256_vis.get_total_steps() << std::endl;
    
    // Show first few steps
    std::cout << "\nFirst 3 visualization steps:" << std::endl;
    for (int i = 0; i < std::min(3, sha256_vis.get_total_steps()); ++i) {
        const HashStep* step = sha256_vis.get_current_step();
        if (step) {
            std::cout << "Step " << step->round << ": " << step->operation 
                      << " - " << step->description << std::endl;
            sha256_vis.step_forward();
        }
    }
    
    std::cout << std::endl << std::string(60, '=') << std::endl;
    
    // Test MD5
    std::cout << "\nTesting MD5 Visualizer:" << std::endl;
    MD5Visualizer md5_vis;
    
    std::cout << "Input: '" << test_input << "'" << std::endl;
    
    auto md5_result = md5_vis.hash(test_input);
    
    // Convert to hex string (MD5 produces 16 bytes)
    std::stringstream md5_hex;
    md5_hex << std::hex << std::setfill('0');
    for (int i = 0; i < 16; ++i) {  // MD5 produces 16 bytes
        md5_hex << std::setw(2) << static_cast<int>(md5_result[i]);
    }
    
    std::cout << "MD5 Hash: " << md5_hex.str() << std::endl;
    std::cout << "Total steps recorded: " << md5_vis.get_total_steps() << std::endl;
    
    // Show first few steps
    std::cout << "\nFirst 3 visualization steps:" << std::endl;
    for (int i = 0; i < std::min(3, md5_vis.get_total_steps()); ++i) {
        const HashStep* step = md5_vis.get_current_step();
        if (step) {
            std::cout << "Step " << step->round << ": " << step->operation 
                      << " - " << step->description << std::endl;
            md5_vis.step_forward();
        }
    }
    
    std::cout << std::endl << std::string(60, '=') << std::endl;
    
    // Test export functionality
    std::cout << "\nTesting export functionality:" << std::endl;
    
    // Export SHA-256 steps
    bool export_success = sha256_vis.export_steps_to_file("sha256_demo_export.json");
    if (export_success) {
        std::cout << "✓ SHA-256 steps exported to sha256_demo_export.json" << std::endl;
    } else {
        std::cout << "✗ Failed to export SHA-256 steps" << std::endl;
    }
    
    // Export MD5 steps
    export_success = md5_vis.export_steps_to_file("md5_demo_export.json");
    if (export_success) {
        std::cout << "✓ MD5 steps exported to md5_demo_export.json" << std::endl;
    } else {
        std::cout << "✗ Failed to export MD5 steps" << std::endl;
    }
    
    std::cout << std::endl << "=== Demo completed successfully! ===" << std::endl;
    std::cout << "The exported JSON files contain detailed step-by-step information" << std::endl;
    std::cout << "about the hash computation process for educational analysis." << std::endl;
    
    return 0;
}