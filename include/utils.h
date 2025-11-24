#ifndef UTILS_H
#define UTILS_H

#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#include <wincrypt.h>
#else
#include <unistd.h>
#endif

// Platform-specific secure memory clearing
#ifdef _WIN32
#define SECURE_ZERO_MEMORY(ptr, size) SecureZeroMemory(ptr, size)
#else
extern "C" void explicit_bzero(void* ptr, size_t size);
#define SECURE_ZERO_MEMORY(ptr, size) explicit_bzero(ptr, size)
#endif

// Constant-time comparison functions
int constant_time_compare(const void* a, const void* b, size_t size);
int constant_time_compare_bytes(const uint8_t* a, const uint8_t* b, size_t size);

// Secure random number generation
std::vector<uint8_t> generate_secure_random(size_t length);
bool fill_secure_random(void* buffer, size_t length);

// Hex encoding/decoding utilities
std::string bytes_to_hex_string(const uint8_t* bytes, size_t length);
std::vector<uint8_t> hex_string_to_bytes(const std::string& hex);

// File utilities
bool read_file_to_vector(const std::string& filename, std::vector<uint8_t>& data);
bool write_vector_to_file(const std::string& filename, const std::vector<uint8_t>& data);

// Memory utilities
void secure_zero_memory(void* ptr, size_t size);
template<typename T>
void secure_zero(T& object) {
    secure_zero_memory(&object, sizeof(T));
}

// Cross-platform time functions
uint64_t get_monotonic_time_ms();

// Error handling
class SystemException : public std::exception {
private:
    std::string message;
    int error_code;
public:
    SystemException(const std::string& msg, int code = 0) 
        : message(msg), error_code(code) {}
    const char* what() const noexcept override { return message.c_str(); }
    int get_error_code() const { return error_code; }
};

#endif // UTILS_H