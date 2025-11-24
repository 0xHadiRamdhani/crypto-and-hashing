#include "utils.h"
#include <fstream>
#include <sstream>
#include <chrono>
#include <stdexcept>

#ifdef __linux__
#include <sys/random.h>
#elif defined(__APPLE__)
#include <Security/Security.h>
#endif

// Constant-time comparison to prevent timing attacks
int constant_time_compare(const void* a, const void* b, size_t size) {
    const uint8_t* pa = static_cast<const uint8_t*>(a);
    const uint8_t* pb = static_cast<const uint8_t*>(b);
    
    uint8_t result = 0;
    for (size_t i = 0; i < size; i++) {
        result |= pa[i] ^ pb[i];
    }
    
    return (result == 0) ? 1 : 0;
}

int constant_time_compare_bytes(const uint8_t* a, const uint8_t* b, size_t size) {
    return constant_time_compare(a, b, size);
}

// Secure random number generation
std::vector<uint8_t> generate_secure_random(size_t length) {
    std::vector<uint8_t> result(length);
    
    if (!fill_secure_random(result.data(), length)) {
        throw SystemException("Failed to generate secure random bytes");
    }
    
    return result;
}

bool fill_secure_random(void* buffer, size_t length) {
#ifdef _WIN32
    HCRYPTPROV hProvider = 0;
    
    if (!CryptAcquireContext(&hProvider, NULL, NULL, PROV_RSA_FULL, CRYPT_VERIFYCONTEXT)) {
        return false;
    }
    
    bool success = CryptGenRandom(hProvider, static_cast<DWORD>(length), static_cast<BYTE*>(buffer));
    CryptReleaseContext(hProvider, 0);
    
    return success;
#elif defined(__linux__)
    ssize_t result = getrandom(buffer, length, 0);
    return result == static_cast<ssize_t>(length);
#elif defined(__APPLE__)
    int result = SecRandomCopyBytes(kSecRandomDefault, length, static_cast<uint8_t*>(buffer));
    return result == errSecSuccess;
#else
    // Fallback to /dev/urandom
    std::ifstream urandom("/dev/urandom", std::ios::binary);
    if (!urandom) {
        return false;
    }
    
    urandom.read(static_cast<char*>(buffer), length);
    return urandom.good();
#endif
}

// Hex encoding/decoding utilities
std::string bytes_to_hex_string(const uint8_t* bytes, size_t length) {
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    
    for (size_t i = 0; i < length; i++) {
        ss << std::setw(2) << bytes[i];
    }
    
    return ss.str();
}

std::vector<uint8_t> hex_string_to_bytes(const std::string& hex) {
    std::vector<uint8_t> result;
    
    if (hex.length() % 2 != 0) {
        throw std::invalid_argument("Hex string must have even length");
    }
    
    for (size_t i = 0; i < hex.length(); i += 2) {
        std::string byte_str = hex.substr(i, 2);
        result.push_back(static_cast<uint8_t>(std::stoul(byte_str, nullptr, 16)));
    }
    
    return result;
}

// File utilities
bool read_file_to_vector(const std::string& filename, std::vector<uint8_t>& data) {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    if (!file) {
        return false;
    }
    
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);
    
    data.resize(size);
    if (!file.read(reinterpret_cast<char*>(data.data()), size)) {
        return false;
    }
    
    return true;
}

bool write_vector_to_file(const std::string& filename, const std::vector<uint8_t>& data) {
    std::ofstream file(filename, std::ios::binary);
    if (!file) {
        return false;
    }
    
    file.write(reinterpret_cast<const char*>(data.data()), data.size());
    return file.good();
}

// Secure memory clearing
void secure_zero_memory(void* ptr, size_t size) {
    SECURE_ZERO_MEMORY(ptr, size);
}

// Cross-platform time functions
uint64_t get_monotonic_time_ms() {
#ifdef _WIN32
    LARGE_INTEGER frequency, counter;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&counter);
    return (counter.QuadPart * 1000) / frequency.QuadPart;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return static_cast<uint64_t>(ts.tv_sec) * 1000 + ts.tv_nsec / 1000000;
#endif
}

// Explicit bzero implementation for non-Windows systems
#ifndef _WIN32
void explicit_bzero(void* ptr, size_t size) {
    volatile uint8_t* p = static_cast<volatile uint8_t*>(ptr);
    while (size--) {
        *p++ = 0;
    }
}
#endif