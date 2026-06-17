#ifndef MOD_BINMOD_H
#define MOD_BINMOD_H

#include <iostream>
#include <cstdint>
#include <cmath>

bool isPrime(uint64_t modulo);
uint64_t mod(uint64_t base, uint64_t power, uint64_t modulo);
uint64_t binaryMod(uint64_t base, uint64_t power, uint64_t modulo);

#endif