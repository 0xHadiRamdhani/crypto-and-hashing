#include "hash_visualizer.h"
#include <sstream>
#include <iomanip>
#include <fstream>
#include <chrono>

// Base HashVisualizer implementation

void HashVisualizer::reset_visualization() {
    current_step = 0;
    is_paused = true;
    is_stepping = false;
    steps.clear();
}

void HashVisualizer::step_forward() {
    if (current_step < static_cast<int>(steps.size()) - 1) {
        current_step++;
        if (step_callback) {
            step_callback(steps[current_step]);
        }
    }
}

void HashVisualizer::step_backward() {
    if (current_step > 0) {
        current_step--;
        if (step_callback) {
            step_callback(steps[current_step]);
        }
    }
}

void HashVisualizer::play_animation() {
    is_paused = false;
    is_stepping = false;
}

void HashVisualizer::pause_animation() {
    is_paused = true;
}

void HashVisualizer::set_animation_speed(int delay_ms) {
    animation_delay_ms = std::max(10, delay_ms); // Minimum 10ms delay
}

const HashStep* HashVisualizer::get_current_step() const {
    if (current_step >= 0 && current_step < static_cast<int>(steps.size())) {
        return &steps[current_step];
    }
    return nullptr;
}

std::string HashVisualizer::export_steps_to_json() const {
    std::stringstream json;
    json << "{\n";
    json << "  \"algorithm\": \"" << algorithm_name << "\",\n";
    json << "  \"total_steps\": " << steps.size() << ",\n";
    json << "  \"steps\": [\n";
    
    for (size_t i = 0; i < steps.size(); ++i) {
        const auto& step = steps[i];
        json << "    {\n";
        json << "      \"round\": " << step.round << ",\n";
        json << "      \"operation\": \"" << step.operation << "\",\n";
        json << "      \"description\": \"" << step.description << "\",\n";
        json << "      \"timestamp_ms\": " << step.timestamp.count() << ",\n";
        
        // Registers
        json << "      \"registers\": [";
        for (int j = 0; j < 8; ++j) {
            json << "\"0x" << std::hex << std::setfill('0') << std::setw(8) << step.registers[j] << "\"";
            if (j < 7) json << ", ";
        }
        json << "],\n";
        
        // Message schedule (if available)
        if (!step.message_schedule.empty()) {
            json << "      \"message_schedule\": [";
            for (size_t j = 0; j < step.message_schedule.size(); ++j) {
                json << "\"0x" << std::hex << std::setfill('0') << std::setw(8) << step.message_schedule[j] << "\"";
                if (j < step.message_schedule.size() - 1) json << ", ";
            }
            json << "]\n";
        } else {
            json << "      \"message_schedule\": []\n";
        }
        
        json << "    }";
        if (i < steps.size() - 1) json << ",";
        json << "\n";
    }
    
    json << "  ]\n";
    json << "}\n";
    
    return json.str();
}

bool HashVisualizer::export_steps_to_file(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file) {
        return false;
    }
    
    file << export_steps_to_json();
    return file.good();
}

void HashVisualizer::record_step(const std::string& operation, const std::array<uint32_t, 8>& regs,
                                 const std::vector<uint32_t>& schedule, const std::string& desc) {
    HashStep step;
    step.round = static_cast<int>(steps.size());
    step.operation = operation;
    step.registers = regs;
    step.message_schedule = schedule;
    step.description = desc;
    step.timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()
    );
    
    steps.push_back(step);
    
    // Call callback if set
    if (step_callback) {
        step_callback(step);
    }
}

std::string HashVisualizer::format_register(uint32_t value) {
    std::stringstream ss;
    ss << "0x" << std::hex << std::setfill('0') << std::setw(8) << value;
    return ss.str();
}

std::string HashVisualizer::format_binary(uint32_t value) {
    std::string binary;
    for (int i = 31; i >= 0; --i) {
        binary += ((value >> i) & 1) ? '1' : '0';
        if (i % 8 == 0 && i > 0) binary += ' ';
    }
    return binary;
}

std::string HashVisualizer::format_hex(uint32_t value) {
    std::stringstream ss;
    ss << std::hex << std::setfill('0') << std::setw(8) << value;
    return ss.str();
}

// Utility function to convert bytes to hex string for display
std::string bytes_to_hex_string(const std::array<uint8_t, 32>& bytes) {
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    
    for (size_t i = 0; i < bytes.size(); ++i) {
        ss << std::setw(2) << static_cast<int>(bytes[i]);
        if ((i + 1) % 4 == 0 && i < bytes.size() - 1) {
            ss << " ";
        }
    }
    
    return ss.str();
}