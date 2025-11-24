#include "hash_visualizer.h"
#include <sstream>
#include <iomanip>
#include <cstring>

// SHA256Visualizer implementation

SHA256Visualizer::SHA256Visualizer() : HashVisualizer("SHA-256") {
    reset();
}

void SHA256Visualizer::reset() {
    // Initial hash values (first 32 bits of fractional parts of square roots of primes 2-19)
    state[0] = 0x6a09e667;
    state[1] = 0xbb67ae85;
    state[2] = 0x3c6ef372;
    state[3] = 0xa54ff53a;
    state[4] = 0x510e527f;
    state[5] = 0x9b05688c;
    state[6] = 0x1f83d9ab;
    state[7] = 0x5be0cd19;
    
    buffer.clear();
    total_bits = 0;
    steps.clear();
}

std::array<uint8_t, 32> SHA256Visualizer::hash(const std::string& input) {
    return hash(reinterpret_cast<const uint8_t*>(input.c_str()), input.length());
}

std::array<uint8_t, 32> SHA256Visualizer::hash(const uint8_t* data, size_t length) {
    reset();
    update(data, length);
    return finalize();
}

void SHA256Visualizer::update(const uint8_t* data, size_t len) {
    for (size_t i = 0; i < len; i++) {
        buffer.push_back(data[i]);
        total_bits += 8;
        
        // Process complete blocks
        if (buffer.size() == 64) {
            std::array<uint8_t, 64> block;
            std::copy(buffer.begin(), buffer.begin() + 64, block.begin());
            compress_with_visualization(block);
            buffer.erase(buffer.begin(), buffer.begin() + 64);
        }
    }
}

// SHA-256 specific functions with visualization recording

uint32_t SHA256Visualizer::rotr(uint32_t x, uint32_t n) {
    return (x >> n) | (x << (32 - n));
}

uint32_t SHA256Visualizer::shr(uint32_t x, uint32_t n) {
    return x >> n;
}

uint32_t SHA256Visualizer::ch(uint32_t x, uint32_t y, uint32_t z) {
    return (x & y) ^ (~x & z);
}

uint32_t SHA256Visualizer::maj(uint32_t x, uint32_t y, uint32_t z) {
    return (x & y) ^ (x & z) ^ (y & z);
}

uint32_t SHA256Visualizer::sigma0(uint32_t x) {
    return rotr(x, 2) ^ rotr(x, 13) ^ rotr(x, 22);
}

uint32_t SHA256Visualizer::sigma1(uint32_t x) {
    return rotr(x, 6) ^ rotr(x, 11) ^ rotr(x, 25);
}

uint32_t SHA256Visualizer::gamma0(uint32_t x) {
    return rotr(x, 7) ^ rotr(x, 18) ^ shr(x, 3);
}

uint32_t SHA256Visualizer::gamma1(uint32_t x) {
    return rotr(x, 17) ^ rotr(x, 19) ^ shr(x, 10);
}

void SHA256Visualizer::compress_with_visualization(const std::array<uint8_t, 64>& block) {
    std::array<uint32_t, 64> W;
    std::array<uint32_t, 8> working_state = state;
    
    // Record initial state
    std::stringstream desc;
    desc << "Starting compression with initial state: ";
    for (int i = 0; i < 8; i++) {
        desc << format_register(working_state[i]);
        if (i < 7) desc << " ";
    }
    record_step("INIT", working_state, {}, desc.str());
    
    // Prepare message schedule
    for (int t = 0; t < 16; t++) {
        W[t] = (static_cast<uint32_t>(block[t * 4]) << 24) |
               (static_cast<uint32_t>(block[t * 4 + 1]) << 16) |
               (static_cast<uint32_t>(block[t * 4 + 2]) << 8) |
               static_cast<uint32_t>(block[t * 4 + 3]);
    }
    
    for (int t = 16; t < 64; t++) {
        W[t] = gamma1(W[t - 2]) + W[t - 7] + gamma0(W[t - 15]) + W[t - 16];
    }
    
    // Record message schedule preparation
    std::vector<uint32_t> first_16_words(W.begin(), W.begin() + 16);
    record_step("MSG_SCHED", working_state, first_16_words, "Message schedule prepared (first 16 words shown)");
    
    // Initialize working variables
    uint32_t a = state[0];
    uint32_t b = state[1];
    uint32_t c = state[2];
    uint32_t d = state[3];
    uint32_t e = state[4];
    uint32_t f = state[5];
    uint32_t g = state[6];
    uint32_t h = state[7];
    
    // Main compression loop with detailed recording
    for (int t = 0; t < 64; t++) {
        uint32_t T1 = h + sigma1(e) + ch(e, f, g) + K[t] + W[t];
        uint32_t T2 = sigma0(a) + maj(a, b, c);
        
        // Record detailed step information
        std::array<uint32_t, 8> current_regs = {a, b, c, d, e, f, g, h};
        std::vector<uint32_t> current_schedule = {W[t], K[t]};
        
        std::stringstream step_desc;
        step_desc << "Round " << t << ": T1=" << format_register(T1) 
                  << ", T2=" << format_register(T2) 
                  << ", W[" << t << "]=" << format_register(W[t])
                  << ", K[" << t << "]=" << format_register(K[t]);
        
        record_step("COMPRESS_" + std::to_string(t), current_regs, current_schedule, step_desc.str());
        
        // Update working variables
        h = g;
        g = f;
        f = e;
        e = d + T1;
        d = c;
        c = b;
        b = a;
        a = T1 + T2;
    }
    
    // Record final compression state
    std::array<uint32_t, 8> final_regs = {a, b, c, d, e, f, g, h};
    record_step("COMPRESS_END", final_regs, {}, "Compression complete, updating hash values");
    
    // Update hash values
    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    state[4] += e;
    state[5] += f;
    state[6] += g;
    state[7] += h;
    
    // Record final state
    record_step("STATE_UPDATE", state, {}, "Hash values updated");
}

void SHA256Visualizer::pad_message() {
    uint64_t bit_length = total_bits;
    size_t current_bytes = buffer.size();
    
    // Calculate padding length
    size_t padding_length;
    if (current_bytes % 64 < 56) {
        padding_length = 56 - (current_bytes % 64);
    } else {
        padding_length = 120 - (current_bytes % 64);
    }
    
    // Add padding bit (1 followed by zeros)
    buffer.push_back(0x80);
    for (size_t i = 1; i < padding_length; i++) {
        buffer.push_back(0x00);
    }
    
    // Append original length as 64-bit big-endian integer
    for (int i = 7; i >= 0; i--) {
        buffer.push_back(static_cast<uint8_t>((bit_length >> (i * 8)) & 0xFF));
    }
    
    record_step("PADDING", state, {}, "Message padded with length " + std::to_string(bit_length) + " bits");
}

std::array<uint8_t, 32> SHA256Visualizer::finalize() {
    pad_message();
    
    // Process all complete blocks
    for (size_t i = 0; i < buffer.size(); i += 64) {
        std::array<uint8_t, 64> block;
        std::copy(buffer.begin() + i, buffer.begin() + i + 64, block.begin());
        compress_with_visualization(block);
    }
    
    // Convert state to byte array (big-endian)
    std::array<uint8_t, 32> result;
    for (int i = 0; i < 8; i++) {
        result[i * 4] = static_cast<uint8_t>((state[i] >> 24) & 0xFF);
        result[i * 4 + 1] = static_cast<uint8_t>((state[i] >> 16) & 0xFF);
        result[i * 4 + 2] = static_cast<uint8_t>((state[i] >> 8) & 0xFF);
        result[i * 4 + 3] = static_cast<uint8_t>(state[i] & 0xFF);
    }
    
    record_step("FINAL", state, {}, "Hash computation complete: " + bytes_to_hex_string(result));
    
    return result;
}