#ifndef CONTRACTS_H
#define CONTRACTS_H

// при ошибке prime_count возвращает -1 а e возвращает NAN.
int prime_count(int a, int b);
float e(int x);

// Типы указателей нужны программе №2, которая получает адреса через dlsym.
typedef int (*PrimeCountFunc)(int, int);
typedef float (*EFunc)(int);

#endif
