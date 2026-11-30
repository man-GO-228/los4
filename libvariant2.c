#include "contracts.h"

#include <math.h>
#include <stdlib.h>

int prime_count(int a, int b)
{
    if (a < 1 || b < a)
    {
        return -1;
    }
    if (b == 1)
    {
        return 0;
    }


    // не вычеркнуто. calloc сразу заполняет весь массив нулями.
    unsigned char *crossed = calloc((size_t)b + 1, sizeof(*crossed));
    if (crossed == NULL)
    {
        return -1;
    }
    crossed[0] = 1;
    crossed[1] = 1;

    for (long long i = 2; i * i <= b; i++)
    {
        if (crossed[i] == 0)
        {
            // Кратные i меньше i*i уже вычеркнули меньшие делители.
            for (long long multiple = i * i; multiple <= b; multiple += i)
            {
                crossed[multiple] = 1;
            }
        }
    }

    int count = 0;
    for (long long number = a; number <= b; number++)
    {
        if (crossed[number] == 0)
        {
            count++;
        }
    }

    free(crossed);
    return count;
}

float e(int x)
{
    if (x < 0)
    {
        return NAN;
    }

    double term = 1.0;  
    double sum = term;

    for (int n = 1; n <= x; n++)
    {
        term = term / n;

        double next_sum = sum + term;
        if (next_sum == sum)
        {
            // член уже слишком мал для double, а следующие ещё меньше.
            break;
        }
        sum = next_sum;
    }

    return (float)sum;
}
