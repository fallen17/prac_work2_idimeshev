#ifndef EXT_EUCLID_H
#define EXT_EUCLID_H

#include <iostream>
#include <cstdint>

int64_t extEu(int64_t c_init, int64_t m_init, int64_t &u_res, int64_t &v_res);
void printModInv(int64_t c_init, int64_t m_init, int64_t gcd, int64_t u);

#endif