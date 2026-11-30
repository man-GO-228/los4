#include "input.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int read_numbers(int numbers[], int capacity)
{
    char line[256];
    if (fgets(line, sizeof(line), stdin) == NULL)
    {
        return INPUT_END;
    }

    // дочитываем её до конца
    if (strchr(line, '\n') == NULL)
    {
        int ch = getchar();
        if (ch != '\n' && ch != EOF)
        {
            do
            {
                ch = getchar();
            }
            while (ch != '\n' && ch != EOF);
            return INPUT_ERROR;
        }
    }

    int count = 0;
    char *position = line;

    while (*position != '\0')
    {
        if (isspace((unsigned char)*position))
        {
            position++;
            continue;
        }

        if (count == capacity)
        {
            return INPUT_ERROR;
        }

        
        char *end;
        errno = 0;
        long number = strtol(position, &end, 10);//читаем число в лонг, энд это указатель на элемент на котором остановили чтение
        if (end == position || errno == ERANGE || number < INT_MIN || number > INT_MAX)
        {
            return INPUT_ERROR;
        }
        if (*end != '\0' && !isspace((unsigned char)*end))//после числа не конец строки и не пробел
        {
            return INPUT_ERROR;
        }

        numbers[count] = (int)number;
        count++;
        position = end;
    }

    return count;
}
