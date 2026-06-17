#include "../include/extEuclid.h"

int64_t extEu(int64_t c_init, int64_t m_init, int64_t &u_res, int64_t &v_res) {
    std::cout << "Шаг\tc\tm\tq\tr\tu\tv" << std::endl;
    int64_t c = c_init;
    int64_t m = m_init;
    int64_t u0 = 1, u1 = 0;
    int64_t v0 = 0, v1 = 1;
    int64_t step = 1;

    while (m != 0) {
        int64_t q = c / m;
        int64_t r = c % m;

        std::cout << step << "\t" << c << "\t" << m << "\t" << q << "\t" << r << "\t" << u0 << "\t" << v0 << std::endl;

        int64_t next_u = u0 - q * u1;
        int64_t next_v = v0 - q * v1;

        c = m;
        m = r;
        u0 = u1;
        u1 = next_u;
        v0 = v1;
        v1 = next_v;
        step++;
    }
    std::cout << step << "\t" << c << "\t0\t-\t-\t" << u0 << "\t" << v0 << std::endl;

    u_res = u0;
    v_res = v0;
    return c;
}

void printModInv(int64_t c_init, int64_t m_init, int64_t gcd, int64_t u) {
    std::cout << "\nРезультат алгоритма: " << std::endl;

    if (gcd != 1) {
        std::cout << "Взаимообратного числа не существует (НОД = " << gcd << " != 1)" << std::endl;
    } else {
        int64_t d = (u % m_init + m_init) % m_init;

        std::cout << "Взаимообратное число d = " << d << std::endl;
        std::cout << "Проверка: (" << c_init << " * " << d << ") mod " << m_init << " = " << (c_init * d) % m_init << std::endl;
    }
}

    
