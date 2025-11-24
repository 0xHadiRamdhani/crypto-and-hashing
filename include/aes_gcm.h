#ifndef AES_GCM_H
#define AES_GCM_H

#include <array>
#include <cstdint>
#include <string>
#include <vector>
#include <memory>

#ifdef _WIN32
#include <windows.h>
#include <wincrypt.h>
#else
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/pkcs5.h>
#endif

class AES256GCM {
private:
    static constexpr size_t KEY_SIZE = 32;
    static constexpr size_t IV_SIZE = 12;
    static constexpr size_t TAG_SIZE = 16;
    static constexpr size_t SALT_SIZE = 32;
    static constexpr size_t PBKDF2_ROUNDS = 100000;

    std::array<uint8_t, KEY_SIZE> key;
    std::array<uint8_t, IV_SIZE> iv;
    std::array<uint8_t, TAG_SIZE> tag;

#ifdef _WIN32
    HCRYPTPROV hProvider;
#else
    EVP_CIPHER_CTX* ctx;
#endif

    bool initialized;

    // Secure memory operations
    void secure_zero(void* ptr, size_t size);
    int constant_time_compare(const void* a, const void* b, size_t size);

public:
    AES256GCM();
    ~AES256GCM();

    // Key derivation using PBKDF2-HMAC-SHA-256
    bool derive_key(const std::string& password, const std::array<uint8_t, SALT_SIZE>& salt);
    bool derive_key(const std::string& password);

    // Encryption/Decryption
    bool encrypt(const std::vector<uint8_t>& plaintext, 
                 std::vector<uint8_t>& ciphertext,
                 const std::vector<uint8_t>& aad = {});
    
    bool decrypt(const std::vector<uint8_t>& ciphertext,
                 std::vector<uint8_t>& plaintext,
                 const std::vector<uint8_t>& aad = {});

    // Stream-based processing for large files
    bool encrypt_file(const std::string& input_file, 
                      const std::string& output_file,
                      const std::vector<uint8_t>& aad = {},
                      size_t chunk_size = 1024 * 1024); // 1MB chunks
    
    bool decrypt_file(const std::string& input_file,
                      const std::string& output_file,
                      const std::vector<uint8_t>& aad = {},
                      size_t chunk_size = 1024 * 1024);

    // Getters
    std::array<uint8_t, IV_SIZE> get_iv() const { return iv; }
    std::array<uint8_t, TAG_SIZE> get_tag() const { return tag; }
    std::array<uint8_t, SALT_SIZE> get_salt() const;

    // Utility functions
    static std::vector<uint8_t> generate_random_bytes(size_t length);
    static std::string bytes_to_hex(const std::vector<uint8_t>& bytes);
    static std::vector<uint8_t> hex_to_bytes(const std::string& hex);
};

// Exception classes
class CryptoException : public std::exception {
private:
    std::string message;
public:
    CryptoException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

class AuthenticationException : public CryptoException {
public:
    AuthenticationException() : CryptoException("Authentication failed - invalid key or corrupted data") {}
};

#endif // AES_GCM_H