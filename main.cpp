#include "include/modBinMod.h"
#include "include/shamir.h"
#include "include/extEuclid.h"
#include <iostream>
#include <gmpxx.h>
#include <string>

using namespace std;

mpz_class p("4611686018427387847"); 

enum class Command {
    MOD_BINMOD = 1,
    EXT_EUCLID,
    SHAMIR,
    UNKNOWN
};

Command getCommand(const int& command) {
    if (command == 1) return Command::MOD_BINMOD;
    if (command == 2 || command == 3) return Command::EXT_EUCLID;
    if (command == 4) return Command::SHAMIR;
    return Command::UNKNOWN;
}

void printList() {
    cout << "\nВведите номер задания или 0 для выхода:" << endl;
    cout << "1. Возведение в степень по модулю;" << endl;
    cout << "2/3. Расширенный алгоритм Евклида;" << endl;
    cout << "4. Шифровка/дешифровка бинарного файла;" << endl;
    return;
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");

    int commandNumber;
    while (true) {
        printList();
        if (!(cin >> commandNumber)) { cout << "Это не число..." << endl;
             cin.clear(); cin.ignore(1000, '\n'); continue;}
        if (commandNumber == 0) break;   
        Command command = getCommand(commandNumber);
        switch (command) {
            case Command::MOD_BINMOD: {
                uint64_t base, power, modulo;
                cout << "Введите основание: ";
                if (!(cin >> base)) { cin.clear(); cin.ignore(1000, '\n'); break; }

                cout << "Введите степень: ";
                if (!(cin >> power)) { cin.clear(); cin.ignore(1000, '\n'); break; }

                cout << "Введите модуль: ";
                if (!(cin >> modulo)) { cin.clear(); cin.ignore(1000, '\n'); break; }
                if (!isPrime(modulo)) {
                    cout << "Ошибка: modulo - не простое число" << endl;
                    break;
                }
                if (base % modulo == 0) {
                    cout << "Ошибка: Условие НОД(base, modulo) = 1 не выполнено" << endl;
                    break;
                }
                if (base < 1) {
                    cout << "Ошибка: основание должно быть больше или равно 1" << endl;
                    break;
                }
                uint64_t res1 = mod(base, power, modulo);
                uint64_t res2 = binaryMod(base, power, modulo);
                cout << "\nИтоговый результат по теореме Ферма: " << res1 << endl;
                cout << "Итоговый результат по бинарному методу: " << res2 << endl;
                break;
            }
            case Command::SHAMIR:{                                
                gmp_randclass rng(gmp_randinit_default);
                rng.seed(chrono::steady_clock::now().time_since_epoch().count());

                mpz_class Ca = generateKey(p, rng);
                mpz_class Cb = generateKey(p, rng);
                mpz_class Da = modInverse(Ca, p - 1); 
                mpz_class Db = modInverse(Cb, p - 1); 

                string filename = "Laufey_Lover_girl.mp3";

                cout << "Модуль p (общее простое число): " << p << endl;
                cout << "Ключи Алисы: Шифрующий (Ca)=" << Ca << ", Дешифрующий (Da)=" << Da << endl;
                cout << "Ключи Боба:  Шифрующий (Cb)=" << Cb << ", Дешифрующий (Db)=" << Db << endl;

                cout << "\nШаг 1 :" << endl;
                cout << "   Алиса -> Боб" << endl;
                cout << "   Действие: Алиса шифрует исходный файл своим ключом Ca." << endl;
                cout << "   Математика: x_A = x^Ca mod p" << endl;
                encryptFileInitial(filename, "step1.bin", Ca);

                cout << "\nШаг 2 :" << endl;
                cout << "   Боб -> Алиса" << endl;
                cout << "   Действие: Боб получает 'step1.bin' и накладывает поверх свой шифр Cb." << endl;
                cout << "   Математика: x_AB = (x_A)^Cb mod p = x^(Ca*Cb) mod p" << endl;
                transformFile("step1.bin", "step2.bin", Cb);

                cout << "\nШаг 3 :" << endl;
                cout << "   Алиса -> Боб" << endl;
                cout << "   Действие: Алиса снимает свой шифр, используя обратный ключ Da." << endl;
                cout << "   Математика: x_B = (x_AB)^Da mod p = x^Cb mod p" << endl;
                transformFile("step2.bin", "step3.bin", Da);

                cout << "\nШаг 4 :" << endl;
                cout << "   Боб (Финал)" << endl;
                cout << "   Действие: Боб снимает свой последний шифр ключом Db и восстанавливает файл." << endl;
                cout << "   Математика: x = (x_B)^Db mod p" << endl;
                decryptFileFinal("step3.bin", "decrypted_" + filename, Db);
                break;
            }
            case Command::EXT_EUCLID:{
                int64_t c_input, m_input;
                int64_t u_final, v_final;

                std::cout << "Введите число: ";
                if (!(std::cin >> c_input)) return 0;
                std::cout << "Введите модуль: ";
                if (!(std::cin >> m_input)) return 0;

                uint64_t gcd = extEu(c_input, m_input, u_final, v_final);
                printModInv(c_input, m_input, gcd, u_final);
                break;
            }
            default: {
                cout << "Неверный номер задания..." << endl;
                break;
            }}}
    return 0;
}