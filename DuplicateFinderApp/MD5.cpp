#include "MD5.h"
#include <cstring>

#define F(x,y,z) (((x) & (y)) | (~(x) & (z)))
#define G(x,y,z) (((x) & (z)) | ((y) & ~(z)))
#define H(x,y,z) ((x) ^ (y) ^ (z))
#define I(x,y,z) ((y) ^ ((x) | ~(z)))

#define ROTL(x,n) (((x) << (n)) | ((x) >> (32-(n))))

#define FF(a,b,c,d,x,s,ac) { (a) += F(b,c,d) + (x) + (uint32_t)(ac); (a)=ROTL(a,s); (a)+=b; }
#define GG(a,b,c,d,x,s,ac) { (a) += G(b,c,d) + (x) + (uint32_t)(ac); (a)=ROTL(a,s); (a)+=b; }
#define HH(a,b,c,d,x,s,ac) { (a) += H(b,c,d) + (x) + (uint32_t)(ac); (a)=ROTL(a,s); (a)+=b; }
#define II(a,b,c,d,x,s,ac) { (a) += I(b,c,d) + (x) + (uint32_t)(ac); (a)=ROTL(a,s); (a)+=b; }

MD5::MD5() {
    finalized = false;
    count[0] = count[1] = 0;

    state[0] = 0x67452301;
    state[1] = 0xEFCDAB89;
    state[2] = 0x98BADCFE;
    state[3] = 0x10325476;
}

void MD5::decode(uint32_t* out, const uint8_t* in, size_t len) {
    for (size_t i = 0, j = 0; j < len; i++, j += 4) {
        out[i] =
            (uint32_t)in[j] |
            ((uint32_t)in[j + 1] << 8) |
            ((uint32_t)in[j + 2] << 16) |
            ((uint32_t)in[j + 3] << 24);
    }
}

void MD5::encode(uint8_t* out, const uint32_t* in, size_t len) {
    for (size_t i = 0, j = 0; j < len; i++, j += 4) {
        out[j] = in[i] & 0xff;
        out[j + 1] = (in[i] >> 8) & 0xff;
        out[j + 2] = (in[i] >> 16) & 0xff;
        out[j + 3] = (in[i] >> 24) & 0xff;
    }
}

void MD5::transform(const uint8_t block[64]) {
    uint32_t a = state[0], b = state[1], c = state[2], d = state[3];
    uint32_t x[16];

    decode(x, block, 64);

 
    FF(a, b, c, d, x[0], 7, 0xd76aa478);
    FF(d, a, b, c, x[1], 12, 0xe8c7b756);
    FF(c, d, a, b, x[2], 17, 0x242070db);
    FF(b, c, d, a, x[3], 22, 0xc1bdceee);
    FF(a, b, c, d, x[4], 7, 0xf57c0faf);
    FF(d, a, b, c, x[5], 12, 0x4787c62a);
    FF(c, d, a, b, x[6], 17, 0xa8304613);
    FF(b, c, d, a, x[7], 22, 0xfd469501);

  
    GG(a, b, c, d, x[1], 5, 0xf61e2562);
    GG(d, a, b, c, x[6], 9, 0xc040b340);
    GG(c, d, a, b, x[11], 14, 0x265e5a51);
    GG(b, c, d, a, x[0], 20, 0xe9b6c7aa);

   
    HH(a, b, c, d, x[5], 4, 0xfffa3942);
    HH(d, a, b, c, x[8], 11, 0x8771f681);

    
    II(a, b, c, d, x[0], 6, 0xf4292244);
    II(d, a, b, c, x[7], 10, 0x432aff97);

    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
}

void MD5::update(const unsigned char* input, size_t length) {
    size_t index = (count[0] >> 3) & 0x3F;

    if ((count[0] += (uint32_t)(length << 3)) < (length << 3))
        count[1]++;
    count[1] += (uint32_t)(length >> 29);

    size_t partLen = 64 - index;
    size_t i = 0;

    if (length >= partLen) {
        memcpy(&buffer[index], input, partLen);
        transform(buffer);

        for (i = partLen; i + 63 < length; i += 64)
            transform(&input[i]);

        index = 0;
    }

    memcpy(&buffer[index], &input[i], length - i);
}

void MD5::finalize() {
    if (finalized) return;

    uint8_t bits[8];
    encode(bits, count, 8);

    uint8_t pad[64] = { 0x80 };

    size_t index = (count[0] >> 3) & 0x3f;
    size_t padLen = (index < 56) ? (56 - index) : (120 - index);

    update(pad, padLen);
    update(bits, 8);

    encode(digest, state, 16);
    finalized = true;
}

std::string MD5::hexdigest() const {
    static const char hex[] = "0123456789abcdef";
    std::string s;
    s.reserve(32);

    for (int i = 0; i < 16; i++) {
        s.push_back(hex[(digest[i] >> 4) & 0xF]);
        s.push_back(hex[digest[i] & 0xF]);
    }

    return s;
}