#ifndef HASH_VISUALIZER_H
#define HASH_VISUALIZER_H

#include <array>
#include <cstdint>
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <chrono>

// Structure to hold step-by-step visualization data
struct HashStep {
    int round;
    std::string operation;
    std::array<uint32_t, 8> registers;
    std::vector<uint32_t> message_schedule;
    std::string description;
    std::chrono::milliseconds timestamp;
    
    HashStep() : round(0), timestamp(std::chrono::milliseconds(0)) {}
};

// Base class for educational hash visualizers
class HashVisualizer {
protected:
    std::vector<HashStep> steps;
    std::string algorithm_name;
    std::function<void(const HashStep&)> step_callback;
    
    // Animation control
    bool is_paused;
    bool is_stepping;
    int current_step;
    int animation_delay_ms;
    
public:
    HashVisualizer(const std::string& name) 
        : algorithm_name(name), is_paused(true), is_stepping(false), 
          current_step(0), animation_delay_ms(100) {}
    
    virtual ~HashVisualizer() = default;
    
    // Core hashing functions to be implemented by derived classes
    virtual std::array<uint8_t, 32> hash(const std::string& input) = 0;
    virtual std::array<uint8_t, 32> hash(const uint8_t* data, size_t length) = 0;
    
    // Visualization control
    virtual void reset_visualization();
    virtual void step_forward();
    virtual void step_backward();
    virtual void play_animation();
    virtual void pause_animation();
    virtual void set_animation_speed(int delay_ms);
    
    // Step data access
    virtual const HashStep* get_current_step() const;
    virtual const std::vector<HashStep>& get_all_steps() const { return steps; }
    virtual int get_current_step_index() const { return current_step; }
    virtual int get_total_steps() const { return static_cast<int>(steps.size()); }
    
    // Callback for real-time updates
    virtual void set_step_callback(std::function<void(const HashStep&)> callback) {
        step_callback = callback;
    }
    
    // Export functionality
    virtual std::string export_steps_to_json() const;
    virtual bool export_steps_to_file(const std::string& filename) const;
    
    // Utility functions
    virtual std::string get_algorithm_name() const { return algorithm_name; }
    virtual bool is_animation_complete() const { return current_step >= static_cast<int>(steps.size()); }
    
protected:
    // Helper functions for step recording
    virtual void record_step(const std::string& operation, const std::array<uint32_t, 8>& regs,
                           const std::vector<uint32_t>& schedule, const std::string& desc);
    
    // Utility functions for visualization
    static std::string format_register(uint32_t value);
    static std::string format_binary(uint32_t value);
    static std::string format_hex(uint32_t value);
};

// SHA-256 Educational Visualizer
class SHA256Visualizer : public HashVisualizer {
private:
    std::array<uint32_t, 8> state;
    std::vector<uint8_t> buffer;
    uint64_t total_bits;
    
    // Constants
    static constexpr uint32_t K[64] = {
        0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
        0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
        0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
        0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
        0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
        0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
        0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7,
        0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
        0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
        0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
        0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
        0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
        0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5,
        0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
        0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
        0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
    };
    
public:
    SHA256Visualizer();
    
    // Implementation of virtual functions
    std::array<uint8_t, 32> hash(const std::string& input) override;
    std::array<uint8_t, 32> hash(const uint8_t* data, size_t length) override;
    
private:
    // SHA-256 specific functions with visualization
    uint32_t rotr(uint32_t x, uint32_t n);
    uint32_t shr(uint32_t x, uint32_t n);
    uint32_t ch(uint32_t x, uint32_t y, uint32_t z);
    uint32_t maj(uint32_t x, uint32_t y, uint32_t z);
    uint32_t sigma0(uint32_t x);
    uint32_t sigma1(uint32_t x);
    uint32_t gamma0(uint32_t x);
    uint32_t gamma1(uint32_t x);
    
    void compress_with_visualization(const std::array<uint8_t, 64>& block);
    void pad_message();
    std::array<uint8_t, 32> finalize();
    
    void reset();
    void update(const uint8_t* data, size_t len);
};

// MD5 Educational Visualizer
class MD5Visualizer : public HashVisualizer {
private:
    std::array<uint32_t, 4> state;
    std::vector<uint8_t> buffer;
    uint64_t total_bits;
    
    // Constants
    static constexpr uint32_t K[64] = {
        0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee,
        0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501,
        0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be,
        0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821,
        0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa,
        0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
        0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed,
        0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a,
        0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c,
        0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70,
        0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05,
        0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
        0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039,
        0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1,
        0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1,
        0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391
    };
    
    static constexpr uint32_t S[64] = {
        7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22,
        5, 9, 14, 20, 5, 9, 14, 20, 5, 9, 14, 20, 5, 9, 14, 20,
        4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23,
        6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21
    };
    
public:
    MD5Visualizer();
    
    // Implementation of virtual functions
    std::array<uint8_t, 32> hash(const std::string& input) override;
    std::array<uint8_t, 32> hash(const uint8_t* data, size_t length) override;
    
private:
    // MD5 specific functions with visualization
    uint32_t F(uint32_t x, uint32_t y, uint32_t z);
    uint32_t G(uint32_t x, uint32_t y, uint32_t z);
    uint32_t H(uint32_t x, uint32_t y, uint32_t z);
    uint32_t I(uint32_t x, uint32_t y, uint32_t z);
    uint32_t rotate_left(uint32_t x, uint32_t n);
    
    void compress_with_visualization(const std::array<uint8_t, 64>& block);
    void pad_message();
    std::array<uint8_t, 32> finalize();
    
    void reset();
    void update(const uint8_t* data, size_t len);
};

#endif // HASH_VISUALIZER_H