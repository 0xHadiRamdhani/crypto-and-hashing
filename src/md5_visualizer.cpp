#include "hash_visualizer.h"
#include <sstream>
#include <iomanip>
#include <cstring>

// MD5Visualizer implementation

MD5Visualizer::MD5Visualizer() : HashVisualizer("MD5") {
    reset();
}

void MD5Visualizer::reset() {
    // Initial MD5 hash values (sine of integers in radians)
    state[0] = 0x67452301;
    state[1] = 0xefcdab89;
    state[2] = 0x98badcfe;
    state[3] = 0x10325476;
    
    buffer.clear();
    total_bits = 0;
    steps.clear();
}

std::array<uint8_t, 32> MD5Visualizer::hash(const std::string& input) {
    return hash(reinterpret_cast<const uint8_t*>(input.c_str()), input.length());
}

std::array<uint8_t, 32> MD5Visualizer::hash(const uint8_t* data, size_t length) {
    reset();
    update(data, length);
    return finalize();
}

void MD5Visualizer::update(const uint8_t* data, size_t len) {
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

// MD5 specific functions with visualization recording

uint32_t MD5Visualizer::F(uint32_t x, uint32_t y, uint32_t z) {
    return (x & y) | (~x & z);
}

uint32_t MD5Visualizer::G(uint32_t x, uint32_t y, uint32_t z) {
    return (x & z) | (y & ~z);
}

uint32_t MD5Visualizer::H(uint32_t x, uint32_t y, uint32_t z) {
    return x ^ y ^ z;
}

uint32_t MD5Visualizer::I(uint32_t x, uint32_t y, uint32_t z) {
    return y ^ (x | ~z);
}

uint32_t MD5Visualizer::rotate_left(uint32_t x, uint32_t n) {
    return (x << n) | (x >> (32 - n));
}

void MD5Visualizer::compress_with_visualization(const std::array<uint8_t, 64>& block) {
    std::array<uint32_t, 16> X;
    std::array<uint32_t, 4> working_state = state;
    
    // Record initial state
    std::stringstream desc;
    desc << "Starting MD5 compression with initial state: ";
    for (int i = 0; i < 4; i++) {
        desc << format_register(working_state[i]);
        if (i < 3) desc << " ";
    }
    record_step("INIT", {working_state[0], working_state[1], working_state[2], working_state[3], 0, 0, 0, 0}, {}, desc.str());
    
    // Prepare message block (little-endian)
    for (int i = 0; i < 16; i++) {
        X[i] = (static_cast<uint32_t>(block[i * 4]) << 0) |
               (static_cast<uint32_t>(block[i * 4 + 1]) << 8) |
               (static_cast<uint32_t>(block[i * 4 + 2]) << 16) |
               (static_cast<uint32_t>(block[i * 4 + 3]) << 24);
    }
    
    // Record message block preparation
    std::vector<uint32_t> first_4_words(X.begin(), X.begin() + 4);
    record_step("MSG_BLOCK", {working_state[0], working_state[1], working_state[2], working_state[3], 0, 0, 0, 0}, 
                first_4_words, "Message block prepared (first 4 words shown)");
    
    // Initialize working variables
    uint32_t a = state[0];
    uint32_t b = state[1];
    uint32_t c = state[2];
    uint32_t d = state[3];
    
    // MD5 compression rounds with detailed recording
    for (int round = 0; round < 4; round++) {
        for (int step = 0; step < 16; step++) {
            uint32_t temp;
            uint32_t g;
            uint32_t f;
            
            switch (round) {
                case 0: // Round 1: F function
                    f = F(b, c, d);
                    g = step;
                    break;
                case 1: // Round 2: G function
                    f = G(b, c, d);
                    g = (5 * step + 1) % 16;
                    break;
                case 2: // Round 3: H function
                    f = H(b, c, d);
                    g = (3 * step + 5) % 16;
                    break;
                case 3: // Round 4: I function
                    f = I(b, c, d);
                    g = (7 * step) % 16;
                    break;
            }
            
            int round_step = round * 16 + step;
            temp = d;
            d = c;
            c = b;
            b = b + rotate_left((a + f + K[round_step] + X[g]), S[round_step]);
            a = temp;
            
            // Record detailed step information
            std::array<uint32_t, 8> current_regs = {a, b, c, d, 0, 0, 0, 0};
            std::vector<uint32_t> current_data = {X[g], K[round_step]};
            
            std::stringstream step_desc;
            step_desc << "Round " << round + 1 << " Step " << step + 1 
                      << ": Function=" << (round == 0 ? "F" : round == 1 ? "G" : round == 2 ? "H" : "I")
                      << ", X[" << g << "]=" << format_register(X[g])
                      << ", K[" << round_step << "]=" << format_register(K[round_step])
                      << ", S=" << S[round_step];
            
            record_step("COMPRESS_R" + std::to_string(round + 1) + "_S" + std::to_string(step + 1), 
                         current_regs, current_data, step_desc.str());
        }
    }
    
    // Record final compression state
    std::array<uint32_t, 8> final_regs = {a, b, c, d, 0, 0, 0, 0};
    record_step("COMPRESS_END", final_regs, {}, "Compression complete, updating hash values");
    
    // Update hash values
    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    
    // Record final state
    record_step("STATE_UPDATE", {state[0], state[1], state[2], state[3], 0, 0, 0, 0}, {}, "Hash values updated");
}

void MD5Visualizer::pad_message() {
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
    
    // Append original length as 64-bit little-endian integer
    for (int i = 0; i < 8; i++) {
        buffer.push_back(static_cast<uint8_t>((bit_length >> (i * 8)) & 0xFF));
    }
    
    record_step("PADDING", {state[0], state[1], state[2], state[3], 0, 0, 0, 0}, {}, 
                "Message padded with length " + std::to_string(bit_length) + " bits");
}

std::array<uint8_t, 32> MD5Visualizer::finalize() {
    pad_message();
    
    // Process all complete blocks
    for (size_t i = 0; i < buffer.size(); i += 64) {
        std::array<uint8_t, 64> block;
        std::copy(buffer.begin() + i, buffer.begin() + i + 64, block.begin());
        compress_with_visualization(block);
    }
    
    // Convert state to byte array (little-endian for MD5)
    std::array<uint8_t, 32> result;
    for (int i = 0; i < 4; i++) {
        result[i * 4 + 0] = static_cast<uint8_t>(state[i] & 0xFF);
        result[i * 4 + 1] = static_cast<uint8_t>((state[i] >> 8) & 0xFF);
        result[i * 4 + 2] = static_cast<uint8_t>((state[i] >> 16) & 0xFF);
        result[i * 4 + 3] = static_cast<uint8_t>((state[i] >> 24) & 0xFF);
    }
    
    // Zero out the rest of the 32-byte array
    for (int i = 16; i < 32; i++) {
        result[i] = 0;
    }
    
    record_step("FINAL", {state[0], state[1], state[2], state[3], 0, 0, 0, 0}, {}, 
                "Hash computation complete: " + bytes_to_hex_string(result));
    
    return result;
}