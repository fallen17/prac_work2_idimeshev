#ifndef SHAMIR_H
#define SHAMIR_H

#include <fstream>
#include <chrono>
#include <algorithm>
#include <gmpxx.h>

using namespace std;

extern mpz_class p; 

mpz_class modPow(mpz_class base, mpz_class exp, mpz_class mod);
mpz_class modInverse(mpz_class a, mpz_class m);
mpz_class gcd(mpz_class a, mpz_class b);
mpz_class generateKey(mpz_class modP, gmp_randclass& rng);
void writeFile(ostream& out, mpz_class value);
mpz_class readFile(istream& in);
void encryptFileInitial(const string& in_path, const string& out_path, mpz_class key);
void transformFile(const string& in_path, const string& out_path, mpz_class key);
void decryptFileFinal(const string& in_path, const string& out_path, mpz_class key);

#endif