#include "sha256.h"
#include <sstream>
#include <iomanip>
#include <cstring>

// Rotate right operation
uint32_t SHA256::rotr(uint32_t x, uint32_t n) const {
    return (x >> n) | (x << (32 - n));
}

// Shift right operation
uint32_t SHA256::shr(uint32_t x, uint32_t n) const {
    return x >> n;
}

// Choice function
uint32_t SHA256::ch(uint32_t x, uint32_t y, uint32_t z) const {
    return (x & y) ^ (~x & z);
}

// Majority function
uint32_t SHA256::maj(uint32_t x, uint32_t y, uint32_t z) const {
    return (x & y) ^ (x & z) ^ (y & z);
}

// Sigma0 function
uint32_t SHA256::sigma0(uint32_t x) const {
    return rotr(x, 2) ^ rotr(x, 13) ^ rotr(x, 22);
}

// Sigma1 function
uint32_t SHA256::sigma1(uint32_t x) const {
    return rotr(x, 6) ^ rotr(x, 11) ^ rotr(x, 25);
}

// Gamma0 function
uint32_t SHA256::gamma0(uint32_t x) const {
    return rotr(x, 7) ^ rotr(x, 18) ^ shr(x, 3);
}

// Gamma1 function
uint32_t SHA256::gamma1(uint32_t x) const {
    return rotr(x, 17) ^ rotr(x, 19) ^ shr(x, 10);
}

// SHA-256 compression function
void SHA256::compress(const std::array<uint8_t, 64>& block) {
    std::array<uint32_t, 64> W;
    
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
    
    // Initialize working variables
    uint32_t a = state[0];
    uint32_t b = state[1];
    uint32_t c = state[2];
    uint32_t d = state[3];
    uint32_t e = state[4];
    uint32_t f = state[5];
    uint32_t g = state[6];
    uint32_t h = state[7];
    
    // Main compression loop
    for (int t = 0; t < 64; t++) {
        uint32_t T1 = h + sigma1(e) + ch(e, f, g) + K[t] + W[t];
        uint32_t T2 = sigma0(a) + maj(a, b, c);
        
        h = g;
        g = f;
        f = e;
        e = d + T1;
        d = c;
        c = b;
        b = a;
        a = T1 + T2;
    }
    
    // Update hash values
    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    state[4] += e;
    state[5] += f;
    state[6] += g;
    state[7] += h;
}

// Pad the message according to SHA-256 specification
void SHA256::pad_message() {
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
}

// Finalize the hash
std::array<uint8_t, 32> SHA256::finalize() {
    pad_message();
    
    // Process all complete blocks
    for (size_t i = 0; i < buffer.size(); i += 64) {
        std::array<uint8_t, 64> block;
        std::copy(buffer.begin() + i, buffer.begin() + i + 64, block.begin());
        compress(block);
    }
    
    // Convert state to byte array (big-endian)
    std::array<uint8_t, 32> result;
    for (int i = 0; i < 8; i++) {
        result[i * 4] = static_cast<uint8_t>((state[i] >> 24) & 0xFF);
        result[i * 4 + 1] = static_cast<uint8_t>((state[i] >> 16) & 0xFF);
        result[i * 4 + 2] = static_cast<uint8_t>((state[i] >> 8) & 0xFF);
        result[i * 4 + 3] = static_cast<uint8_t>(state[i] & 0xFF);
    }
    
    return result;
}

// Constructor
SHA256::SHA256() {
    reset();
}

// Reset the hash state
void SHA256::reset() {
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
}

// Update with raw bytes
void SHA256::update(const uint8_t* data, size_t len) {
    for (size_t i = 0; i < len; i++) {
        buffer.push_back(data[i]);
        total_bits += 8;
        
        // Process complete blocks
        if (buffer.size() == 64) {
            std::array<uint8_t, 64> block;
            std::copy(buffer.begin(), buffer.begin() + 64, block.begin());
            compress(block);
            buffer.erase(buffer.begin(), buffer.begin() + 64);
        }
    }
}

// Update with string
void SHA256::update(const std::string& data) {
    update(reinterpret_cast<const uint8_t*>(data.c_str()), data.length());
}

// Get digest
std::array<uint8_t, 32> SHA256::digest() {
    std::vector<uint8_t> original_buffer = buffer;
    uint64_t original_bits = total_bits;
    
    std::array<uint8_t, 32> result = finalize();
    
    // Restore state for potential reuse
    buffer = original_buffer;
    total_bits = original_bits;
    
    return result;
}

// Get hex digest
std::string SHA256::hexdigest() {
    std::array<uint8_t, 32> hash = digest();
    return bytes_to_hex(hash);
}

// Hash a file
bool SHA256::hash_file(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) {
        return false;
    }
    
    return hash_stream(file);
}

// Hash from input stream
bool SHA256::hash_stream(std::istream& input) {
    reset();
    
    const size_t buffer_size = 8192;
    std::vector<uint8_t> buffer(buffer_size);
    
    while (input.good()) {
        input.read(reinterpret_cast<char*>(buffer.data()), buffer_size);
        size_t bytes_read = input.gcount();
        
        if (bytes_read > 0) {
            update(buffer.data(), bytes_read);
        }
    }
    
    return input.eof(); // Return true if we reached EOF, false if there was an error
}

// Utility function to convert bytes to hex string
std::string bytes_to_hex(const std::array<uint8_t, 32>& bytes) {
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    
    for (uint8_t byte : bytes) {
        ss << std::setw(2) << byte;
    }
    
    return ss.str();
}

// Utility function to convert hex string to bytes
std::array<uint8_t, 32> hex_to_bytes(const std::string& hex) {
    std::array<uint8_t, 32> result{};
    
    if (hex.length() != 64) {
        return result;
    }
    
    for (size_t i = 0; i < 32; i++) {
        std::string byte_str = hex.substr(i * 2, 2);
        result[i] = static_cast<uint8_t>(std::stoul(byte_str, nullptr, 16));
    }
    
    return result;
}