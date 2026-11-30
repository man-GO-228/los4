#include "contracts.h"
#include "input.h"

#include <dlfcn.h>
#include <math.h>
#include <stdio.h>

struct Library
{
    void *handle;  // дескриптор
    PrimeCountFunc prime_count;
    EFunc e;
};

static int load_library(const char *path, struct Library *library)
{
    void *handle = dlopen(path, RTLD_NOW);
    if (handle == NULL)
    {
        fprintf(stderr, "%s\n", dlerror());
        return 0;
    }

    dlerror();

    PrimeCountFunc count_primes = (PrimeCountFunc)dlsym(handle, "prime_count");
    const char *error = dlerror();
    if (error != NULL)
    {
        fprintf(stderr, "%s\n", error);
        dlclose(handle);
        return 0;
    }

    EFunc calculate_e = (EFunc)dlsym(handle, "e");
    error = dlerror();
    if (error != NULL)
    {
        fprintf(stderr, "%s\n", error);
        dlclose(handle);
        return 0;
    }

    library->handle = handle;
    library->prime_count = count_primes;
    library->e = calculate_e;
    return 1;
}

int main(void)
{
    const char *paths[] = {"./libvariant1.so", "./libvariant2.so"};
    int current = 0;
    struct Library library;

    if (!load_library(paths[current], &library))
    {
        return 1;
    }

    while (1)
    {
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

        if (count == 1 && values[0] == 0)
        {
            int next = 1 - current;  //  0 на 1 или 1 на 0.
            struct Library next_library;

            if (load_library(paths[next], &next_library))
            {
                dlclose(library.handle);
                library = next_library;
                current = next;
                printf("Реализация %d\n", current + 1);
            }
        }
        else if (count == 3 && values[0] == 1)
        {
            // Здесь вызываем функцию по адресу, который вернул dlsym.
            int result = library.prime_count(values[1], values[2]);
            if (result < 0)
            {
                fprintf(stderr, "Проверьте 1 <= a <= b и доступную память.\n");
            }
            else
            {
                printf("%d\n", result);
            }
        }
        else if (count == 2 && values[0] == 2)
        {
            float result = library.e(values[1]);
            if (isnan(result))
            {
                fprintf(stderr, "Недопустимое значение x для выбранной реализации.\n");
            }
            else
            {
                printf("%.6f\n", result);
            }
        }
        else
        {
            fprintf(stderr, "Введите 0, 1 a b или 2 x.\n");
        }
    }

    // После dlclose адреса из этой библиотеки больше не используем.
    dlclose(library.handle);
    return 0;
}
