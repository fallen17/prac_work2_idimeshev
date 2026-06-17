#include "../include/shamir.h"

mpz_class modPow(mpz_class base, mpz_class exp, mpz_class mod) {
    mpz_class res;
    mpz_powm(res.get_mpz_t(), base.get_mpz_t(), exp.get_mpz_t(), mod.get_mpz_t());
    return res;
}

mpz_class modInverse(mpz_class a, mpz_class m) {
    mpz_class res;
    if (mpz_invert(res.get_mpz_t(), a.get_mpz_t(), m.get_mpz_t()) == 0) {
        return 0; 
    }
    return res;
}

mpz_class gcd(mpz_class a, mpz_class b) {
    mpz_class res;
    mpz_gcd(res.get_mpz_t(), a.get_mpz_t(), b.get_mpz_t());
    return res;
}

mpz_class generateKey(mpz_class modP, gmp_randclass& rng) {
    mpz_class phi = modP - 1;
    mpz_class key;
    mpz_class rangeLimit = phi - 2; 

    do {
        key = rng.get_z_range(rangeLimit) + 2;
    } while (gcd(key, phi) != 1);
    
    return key;
}

void writeFile(ostream& out, mpz_class value) {
    for (int i = 7; i >= 0; --i) {
        mpz_class temp = (value >> (i * 8)) & 0xFF;
        unsigned char byte = (unsigned char)temp.get_ui();
        out.put(byte);
    }
}

mpz_class readFile(istream& in) {
    mpz_class value = 0;
    for (int i = 0; i < 8; ++i) {
        int c = in.get();
        if (c == EOF) break;
        value = (value << 8) | (unsigned char)c;
    }
    return value;
}

void encryptFileInitial(const string& inPath, const string& outPath, mpz_class key) {
    ifstream in(inPath, ios::binary);
    ofstream out(outPath, ios::binary);
    if (!in || !out) return;

    in.seekg(0, ios::end);
    long long fileSize = in.tellg();
    in.seekg(0, ios::beg);

    writeFile(out, mpz_class((uint64_t)fileSize));

    while (in.peek() != EOF) {
        mpz_class block = 0;
        for (int i = 0; i < 4; ++i) {
            int c = in.get();
            if (c != EOF) {
                block = (block << 8) | (unsigned char)c;
            } else break;
        }
        writeFile(out, modPow(block, key, p));
    }
}

void transformFile(const string& inPath, const string& outPath, mpz_class key) {
    ifstream in(inPath, ios::binary);
    ofstream out(outPath, ios::binary);
    if (!in || !out) return;

    mpz_class originalSize = readFile(in);
    writeFile(out, originalSize);

    while (true) {
        mpz_class block = readFile(in);
        if (in.eof()) break;
        writeFile(out, modPow(block, key, p));
    }
}

void decryptFileFinal(const string& inPath, const string& outPath, mpz_class key) {
    ifstream in(inPath, ios::binary);
    ofstream out(outPath, ios::binary);
    if (!in || !out) return;
    mpz_class bytesLeft = readFile(in);

    while (bytesLeft > 0) {
        mpz_class block = readFile(in);
        if (in.eof() && block == 0) break;

        mpz_class val = modPow(block, key, p);
        int chunk = (bytesLeft >= 4) ? 4 : (int)bytesLeft.get_si();
        
        for (int i = chunk - 1; i >= 0; --i) {
            mpz_class temp = (val >> (i * 8)) & 0xFF;
            unsigned char byte = (unsigned char)temp.get_ui();
            out.put(byte);
        }
        bytesLeft -= chunk;
    }
}