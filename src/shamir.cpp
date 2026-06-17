#include "../include/shamir.h"

uint64_t mod_mul(uint64_t a, uint64_t b, uint64_t mod) {
    unsigned __int128 res = a;
    res *= b;
    res %= mod;
    return (uint64_t)res; 
}

uint64_t mod_pow(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp % 2 == 1) result = mod_mul(result, base, mod);
        base = mod_mul(base, base, mod);
        exp /= 2;
    }
    return result;
}

uint64_t mod_inverse(uint64_t a, uint64_t m) {
    int64_t m0 = m, t, q;
    int64_t x0 = 0, x1 = 1;
    if (m == 1) return 0;
    int64_t a_s = a % m;
    while (a_s > 1) {
        q = a_s / m0;
        t = m0;
        m0 = a_s % m0, a_s = t;
        t = x0;
        x0 = x1 - q * x0;
        x1 = t;
    }
    if (x1 < 0) x1 += m;
    return (uint64_t)x1;
}

uint64_t gcd(uint64_t a, uint64_t b) {
    while (b) { a %= b; swap(a, b); }
    return a;
}

uint64_t generate_key(uint64_t mod_p, mt19937& rng) {
    uint64_t phi = mod_p - 1;
    uniform_int_distribution<uint64_t> dist(2, phi - 1);
    uint64_t key;
    do {
        key = dist(rng);
    } while (gcd(key, phi) != 1);
    return key;
}

void write_uint64(ostream& out, uint64_t value) {
    for (int i = 7; i >= 0; --i) {
        unsigned char byte = (value >> (i * 8)) & 0xFF;
        out.put(byte);
    }
}

uint64_t read_uint64(istream& in) {
    uint64_t value = 0;
    for (int i = 0; i < 8; ++i) {
        unsigned char byte = in.get();
        value = (value << 8) | byte;
    }
    return value;
}

void encrypt_file_initial(const string& in_path, const string& out_path, uint64_t key) {
    ifstream in(in_path, ios::binary);
    ofstream out(out_path, ios::binary);
    if (!in || !out) return;

    in.seekg(0, ios::end);
    uint64_t file_size = in.tellg();
    in.seekg(0, ios::beg);

    write_uint64(out, file_size);

    while (in.peek() != EOF) {
        uint64_t block = 0;
        for (int i = 0; i < 4 && in.peek() != EOF; ++i) {
            block = (block << 8) | (unsigned char)in.get();
        }
        write_uint64(out, mod_pow(block, key, p));
    }
}

void transform_file(const string& in_path, const string& out_path, uint64_t key) {
    ifstream in(in_path, ios::binary);
    ofstream out(out_path, ios::binary);
    if (!in || !out) return;

    uint64_t original_size = read_uint64(in);
    write_uint64(out, original_size);

    while (in.peek() != EOF) {
        uint64_t block = read_uint64(in);
        write_uint64(out, mod_pow(block, key, p));
        in.peek();
    }
}

void decrypt_file_final(const string& in_path, const string& out_path, uint64_t key) {
    ifstream in(in_path, ios::binary);
    ofstream out(out_path, ios::binary);
    if (!in || !out) return;

    uint64_t bytes_left = read_uint64(in);

    while (bytes_left > 0) {
        uint64_t block = read_uint64(in);
        uint64_t val = mod_pow(block, key, p);
        
        int chunk = (bytes_left >= 4) ? 4 : (int)bytes_left;
        for (int i = chunk - 1; i >= 0; --i) {
            unsigned char byte = (val >> (i * 8)) & 0xFF;
            out.put(byte);
        }
        bytes_left -= chunk;
        in.peek();
    }
}