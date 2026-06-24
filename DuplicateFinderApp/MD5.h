#pragma once
#include <cstdint>
#include <string>

class MD5 {
public:
    MD5();

    void update(const unsigned char* input, size_t length);
    void finalize();

    std::string hexdigest() const;

private:
    void transform(const uint8_t block[64]);
    void encode(uint8_t* output, const uint32_t* input, size_t len);
    void decode(uint32_t* output, const uint8_t* input, size_t len);

private:
    uint32_t state[4];
    uint32_t count[2];
    uint8_t buffer[64];
    uint8_t digest[16];
    bool finalized;
};