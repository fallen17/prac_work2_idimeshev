#ifndef SHAMIR_H
#define SHAMIR_H

#include <fstream>
#include <vector>
#include <random>
#include <chrono>
#include <algorithm>

const uint64_t p = 32416187509;

using namespace std;

uint64_t mod_mul(uint64_t a, uint64_t b, uint64_t mod);
uint64_t mod_pow(uint64_t base, uint64_t exp, uint64_t mod);
uint64_t mod_inverse(uint64_t a, uint64_t m);
uint64_t gcd(uint64_t a, uint64_t b);
uint64_t generate_key(uint64_t mod_p, mt19937& rng);
void write_file(ostream& out, uint64_t value);
uint64_t read_file(istream& in);
void encrypt_file_initial(const string& in_path, const string& out_path, uint64_t key);
void transform_file(const string& in_path, const string& out_path, uint64_t key);
void decrypt_file_final(const string& in_path, const string& out_path, uint64_t key);

#endif