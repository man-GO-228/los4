#include "contracts.h"
#include "input.h"

#include <math.h>
#include <stdio.h>

int main(void)
{
    while (1)
    {
        // На команду и её аргументы в строке отводим максимум три числа.
        int values[3];
        int count = read_numbers(values, 3);
        if (count == INPUT_END)
        {
            break;
        }
        if (count == 0)
        {
            continue;
        }

        // Линковщик связал программу с libvariant1.so. Вызовы обычные,
        // как если бы функции были объявлены в другом исходном файле.
        if (count == 3 && values[0] == 1)
        {
            int result = prime_count(values[1], values[2]);
            if (result < 0)
            {
                fprintf(stderr, "Границы должны удовлетворять условию 1 <= a <= b.\n");
            }
            else
            {
                printf("%d\n", result);
            }
        }
        else if (count == 2 && values[0] == 2)
        {
            float result = e(values[1]);
            if (isnan(result))
            {
                fprintf(stderr, "x должен быть положительным.\n");
            }
            else
            {
                printf("%.6f\n", result);
            }
        }
        else
        {
            fprintf(stderr, "Введите 1 a b или 2 x.\n");
        }
    }

    return 0;
}
