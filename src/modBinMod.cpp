#include "../include/modBinMod.h"

bool isPrime(uint64_t n) {
    if (n < 2) return false;
    for (uint64_t i = 2; i * i <= n; i++) {
        if (n % i == 0) return false;
    }
    return true;
}

uint64_t mod(uint64_t base, uint64_t power, uint64_t modulo) {
    std::cout << "\nАлгоритм по малой теореме Ферма\n";
    
    if (!isPrime(modulo)) {
        std::cout << "Ошибка: Модуль " << modulo << " не простой. Теорема Ферма не применима.\n";
        return 0; 
    }
    if (base % modulo == 0) {
        std::cout << "Основание кратно модулю. Результат: 0\n";
        return 0;
    }

    uint64_t new_power = power % (modulo - 1);
    std::cout << "Новая степень: " << power << " mod " << (modulo - 1) << " = " << new_power << "\n";
    uint64_t res = 1;
    base %= modulo;
    for (uint64_t i = 1; i <= new_power; i++) {
        res = (res * base) % modulo;
        std::cout << "Шаг " << i << ": промежуточный результат = " << res << "\n";
    }
    return res;
}

uint64_t binaryMod(uint64_t base, uint64_t power, uint64_t modulo) {
    std::cout << "\nБинарное возведение\n";
    uint64_t res = 1;
    base %= modulo;
    uint64_t temp_power = power;

    std::cout << "Вычисляем " << base << "^" << power << " mod " << modulo << "\n";

    int step = 1;
    while (temp_power > 0) {
        std::cout << "Шаг " << step++ << ": Степень = " << temp_power;
        
        if (temp_power % 2 == 1) {
            res = (res * base) % modulo;
            std::cout << " (нечетная). Умножаем результат: res = " << res << "\n";
        } else {
            std::cout << " (четная). Результат не меняем.\n";
        }

        temp_power >>= 1;
        if (temp_power > 0) {
            std::cout << "   Возводим основание в квадрат: " << base << "^2 mod " << modulo;
            base = (base * base) % modulo;
            std::cout << " = " << base << "\n";
        }
    }
    return res;
}