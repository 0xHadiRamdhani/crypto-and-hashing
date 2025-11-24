#include "aes_gcm.h"
#include "utils.h"
#include <cstring>
#include <fstream>

// Constructor
AES256GCM::AES256GCM() : initialized(false) {
#ifdef _WIN32
    hProvider = 0;
    if (!CryptAcquireContext(&hProvider, NULL, NULL, PROV_RSA_FULL, CRYPT_VERIFYCONTEXT)) {
        throw CryptoException("Failed to acquire cryptographic context");
    }
#else
    ctx = EVP_CIPHER_CTX_new();
    if (!ctx) {
        throw CryptoException("Failed to create cipher context");
    }
#endif
}

// Destructor
AES256GCM::~AES256GCM() {
#ifdef _WIN32
    if (hProvider) {
        CryptReleaseContext(hProvider, 0);
    }
#else
    if (ctx) {
        EVP_CIPHER_CTX_free(ctx);
    }
#endif
    
    // Securely zero sensitive data
    secure_zero(key);
    secure_zero(iv);
    secure_zero(tag);
}

// Secure memory clearing
void AES256GCM::secure_zero(void* ptr, size_t size) {
    secure_zero_memory(ptr, size);
}

// Constant-time comparison
int AES256GCM::constant_time_compare(const void* a, const void* b, size_t size) {
    return constant_time_compare_bytes(static_cast<const uint8_t*>(a), static_cast<const uint8_t*>(b), size);
}

// Generate random bytes
std::vector<uint8_t> AES256GCM::generate_random_bytes(size_t length) {
    return generate_secure_random(length);
}

// Convert bytes to hex
std::string AES256GCM::bytes_to_hex(const std::vector<uint8_t>& bytes) {
    return bytes_to_hex_string(bytes.data(), bytes.size());
}

// Convert hex to bytes
std::vector<uint8_t> AES256GCM::hex_to_bytes(const std::string& hex) {
    return hex_string_to_bytes(hex);
}

// Get salt (generate random if not set)
std::array<uint8_t, AES256GCM::SALT_SIZE> AES256GCM::get_salt() const {
    return generate_random_bytes(SALT_SIZE).data()[0];
}

// Derive key from password with provided salt
bool AES256GCM::derive_key(const std::string& password, const std::array<uint8_t, SALT_SIZE>& salt) {
#ifdef _WIN32
    // Windows implementation would use BCryptDeriveKeyPBKDF2
    // For now, we'll use a simplified approach
    throw CryptoException("PBKDF2 not implemented for Windows");
#else
    int result = PKCS5_PBKDF2_HMAC(
        password.c_str(),
        password.length(),
        salt.data(),
        SALT_SIZE,
        PBKDF2_ROUNDS,
        EVP_sha256(),
        KEY_SIZE,
        key.data()
    );
    
    if (result != 1) {
        return false;
    }
    
    // Generate random IV
    std::vector<uint8_t> random_iv = generate_random_bytes(IV_SIZE);
    std::copy(random_iv.begin(), random_iv.end(), iv.begin());
    
    initialized = true;
    return true;
#endif
}

// Derive key from password with random salt
bool AES256GCM::derive_key(const std::string& password) {
    std::array<uint8_t, SALT_SIZE> salt;
    std::vector<uint8_t> random_salt = generate_random_bytes(SALT_SIZE);
    std::copy(random_salt.begin(), random_salt.end(), salt.begin());
    
    return derive_key(password, salt);
}

// Encrypt data
bool AES256GCM::encrypt(const std::vector<uint8_t>& plaintext, 
                       std::vector<uint8_t>& ciphertext,
                       const std::vector<uint8_t>& aad) {
    if (!initialized) {
        throw CryptoException("Key not derived - call derive_key() first");
    }
    
#ifndef _WIN32
    // Initialize encryption operation
    if (EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(), NULL, NULL, NULL) != 1) {
        return false;
    }
    
    // Set IV length
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, IV_SIZE, NULL) != 1) {
        return false;
    }
    
    // Initialize key and IV
    if (EVP_EncryptInit_ex(ctx, NULL, NULL, key.data(), iv.data()) != 1) {
        return false;
    }
    
    // Provide AAD if present
    if (!aad.empty()) {
        int outlen;
        if (EVP_EncryptUpdate(ctx, NULL, &outlen, aad.data(), aad.size()) != 1) {
            return false;
        }
    }
    
    // Encrypt plaintext
    ciphertext.resize(plaintext.size());
    int outlen;
    if (EVP_EncryptUpdate(ctx, ciphertext.data(), &outlen, plaintext.data(), plaintext.size()) != 1) {
        return false;
    }
    
    // Finalize encryption
    if (EVP_EncryptFinal_ex(ctx, ciphertext.data() + outlen, &outlen) != 1) {
        return false;
    }
    
    // Get tag
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, TAG_SIZE, tag.data()) != 1) {
        return false;
    }
    
    return true;
#else
    throw CryptoException("AES-GCM encryption not implemented for Windows");
#endif
}

// Decrypt data
bool AES256GCM::decrypt(const std::vector<uint8_t>& ciphertext,
                       std::vector<uint8_t>& plaintext,
                       const std::vector<uint8_t>& aad) {
    if (!initialized) {
        throw CryptoException("Key not derived - call derive_key() first");
    }
    
#ifndef _WIN32
    // Initialize decryption operation
    if (EVP_DecryptInit_ex(ctx, EVP_aes_256_gcm(), NULL, NULL, NULL) != 1) {
        return false;
    }
    
    // Set IV length
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, IV_SIZE, NULL) != 1) {
        return false;
    }
    
    // Initialize key and IV
    if (EVP_DecryptInit_ex(ctx, NULL, NULL, key.data(), iv.data()) != 1) {
        return false;
    }
    
    // Provide AAD if present
    if (!aad.empty()) {
        int outlen;
        if (EVP_DecryptUpdate(ctx, NULL, &outlen, aad.data(), aad.size()) != 1) {
            return false;
        }
    }
    
    // Decrypt ciphertext
    plaintext.resize(ciphertext.size());
    int outlen;
    if (EVP_DecryptUpdate(ctx, plaintext.data(), &outlen, ciphertext.data(), ciphertext.size()) != 1) {
        return false;
    }
    
    // Set expected tag
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, TAG_SIZE, tag.data()) != 1) {
        return false;
    }
    
    // Finalize decryption and verify tag
    int rv = EVP_DecryptFinal_ex(ctx, plaintext.data() + outlen, &outlen);
    if (rv <= 0) {
        throw AuthenticationException();
    }
    
    return true;
#else
    throw CryptoException("AES-GCM decryption not implemented for Windows");
#endif
}

// Encrypt file with chunked processing
bool AES256GCM::encrypt_file(const std::string& input_file, 
                            const std::string& output_file,
                            const std::vector<uint8_t>& aad,
                            size_t chunk_size) {
    if (!initialized) {
        throw CryptoException("Key not derived - call derive_key() first");
    }
    
    std::ifstream infile(input_file, std::ios::binary);
    if (!infile) {
        return false;
    }
    
    std::ofstream outfile(output_file, std::ios::binary);
    if (!outfile) {
        return false;
    }
    
    // Write salt and IV at the beginning of the file
    std::array<uint8_t, SALT_SIZE> salt;
    std::vector<uint8_t> random_salt = generate_random_bytes(SALT_SIZE);
    std::copy(random_salt.begin(), random_salt.end(), salt.begin());
    
    outfile.write(reinterpret_cast<const char*>(salt.data()), SALT_SIZE);
    outfile.write(reinterpret_cast<const char*>(iv.data()), IV_SIZE);
    
#ifndef _WIN32
    // Initialize encryption operation
    if (EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(), NULL, NULL, NULL) != 1) {
        return false;
    }
    
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, IV_SIZE, NULL) != 1) {
        return false;
    }
    
    if (EVP_EncryptInit_ex(ctx, NULL, NULL, key.data(), iv.data()) != 1) {
        return false;
    }
    
    // Provide AAD if present
    if (!aad.empty()) {
        int outlen;
        if (EVP_EncryptUpdate(ctx, NULL, &outlen, aad.data(), aad.size()) != 1) {
            return false;
        }
    }
    
    // Process file in chunks
    std::vector<uint8_t> chunk(chunk_size);
    std::vector<uint8_t> encrypted_chunk(chunk_size + EVP_CIPHER_block_size(ctx));
    
    while (infile.good()) {
        infile.read(reinterpret_cast<char*>(chunk.data()), chunk_size);
        size_t bytes_read = infile.gcount();
        
        if (bytes_read > 0) {
            int outlen;
            if (EVP_EncryptUpdate(ctx, encrypted_chunk.data(), &outlen, chunk.data(), bytes_read) != 1) {
                return false;
            }
            outfile.write(reinterpret_cast<const char*>(encrypted_chunk.data()), outlen);
        }
    }
    
    // Finalize encryption
    int outlen;
    if (EVP_EncryptFinal_ex(ctx, encrypted_chunk.data(), &outlen) != 1) {
        return false;
    }
    outfile.write(reinterpret_cast<const char*>(encrypted_chunk.data()), outlen);
    
    // Get and write tag
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, TAG_SIZE, tag.data()) != 1) {
        return false;
    }
    outfile.write(reinterpret_cast<const char*>(tag.data()), TAG_SIZE);
    
    return infile.eof() && outfile.good();
#else
    throw CryptoException("File encryption not implemented for Windows");
#endif
}

// Decrypt file with chunked processing
bool AES256GCM::decrypt_file(const std::string& input_file,
                            const std::string& output_file,
                            const std::vector<uint8_t>& aad,
                            size_t chunk_size) {
    if (!initialized) {
        throw CryptoException("Key not derived - call derive_key() first");
    }
    
    std::ifstream infile(input_file, std::ios::binary);
    if (!infile) {
        return false;
    }
    
    std::ofstream outfile(output_file, std::ios::binary);
    if (!outfile) {
        return false;
    }
    
    // Read salt and IV from the beginning of the file
    std::array<uint8_t, SALT_SIZE> salt;
    infile.read(reinterpret_cast<char*>(salt.data()), SALT_SIZE);
    infile.read(reinterpret_cast<char*>(iv.data()), IV_SIZE);
    
    // Derive key from password using the salt from the file
    // Note: In a real implementation, you'd need the password here
    // For this example, we assume the key is already derived
    
#ifndef _WIN32
    // Initialize decryption operation
    if (EVP_DecryptInit_ex(ctx, EVP_aes_256_gcm(), NULL, NULL, NULL) != 1) {
        return false;
    }
    
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, IV_SIZE, NULL) != 1) {
        return false;
    }
    
    if (EVP_DecryptInit_ex(ctx, NULL, NULL, key.data(), iv.data()) != 1) {
        return false;
    }
    
    // Provide AAD if present
    if (!aad.empty()) {
        int outlen;
        if (EVP_DecryptUpdate(ctx, NULL, &outlen, aad.data(), aad.size()) != 1) {
            return false;
        }
    }
    
    // Process file in chunks (excluding salt, IV, and tag)
    infile.seekg(0, std::ios::end);
    size_t file_size = infile.tellg();
    infile.seekg(SALT_SIZE + IV_SIZE, std::ios::beg);
    
    size_t encrypted_data_size = file_size - SALT_SIZE - IV_SIZE - TAG_SIZE;
    size_t remaining = encrypted_data_size;
    
    std::vector<uint8_t> chunk(chunk_size);
    std::vector<uint8_t> decrypted_chunk(chunk_size + EVP_CIPHER_block_size(ctx));
    
    while (remaining > 0 && infile.good()) {
        size_t to_read = std::min(chunk_size, remaining);
        infile.read(reinterpret_cast<char*>(chunk.data()), to_read);
        size_t bytes_read = infile.gcount();
        
        if (bytes_read > 0) {
            int outlen;
            if (EVP_DecryptUpdate(ctx, decrypted_chunk.data(), &outlen, chunk.data(), bytes_read) != 1) {
                return false;
            }
            outfile.write(reinterpret_cast<const char*>(decrypted_chunk.data()), outlen);
            remaining -= bytes_read;
        }
    }
    
    // Read and set tag
    infile.read(reinterpret_cast<char*>(tag.data()), TAG_SIZE);
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, TAG_SIZE, tag.data()) != 1) {
        return false;
    }
    
    // Finalize decryption and verify tag
    int outlen;
    int rv = EVP_DecryptFinal_ex(ctx, decrypted_chunk.data(), &outlen);
    if (rv <= 0) {
        throw AuthenticationException();
    }
    
    outfile.write(reinterpret_cast<const char*>(decrypted_chunk.data()), outlen);
    
    return infile.eof() && outfile.good();
#else
    throw CryptoException("File decryption not implemented for Windows");
#endif
}