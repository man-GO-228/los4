#include "contracts.h"

#include <math.h>

int prime_count(int a, int b)
{
    if (a < 1 || b < a)
    {
        return -1;
    }

    if (a == 1)
    {
        a = 2;
    }

    int count = 0;

    for (long long number = a; number <= b; number++)
    {
        int is_prime = 1;

        for (int divisor = 2; divisor < number; divisor++)
        {
            if (number % divisor == 0)
            {
                is_prime = 0;
                break;
            }
        }

        if (is_prime)
        {
            count++;
        }
    }

    return count;
}

float e(int x)
{
    if (x <= 0)
    {
        return NAN;
    }
    return (float)pow(1.0 + 1.0 / x, x);
}
