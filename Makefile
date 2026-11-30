CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2

.PHONY: all clean

all: libvariant1.so libvariant2.so program1 program2

# -fPIC позволяет загрузить код по любому адресу, -shared создаёт .so.
# -lm нужен первой библиотеке для pow.
libvariant1.so: libvariant1.c contracts.h
	$(CC) $(CFLAGS) -fPIC -shared libvariant1.c -o $@ -lm

libvariant2.so: libvariant2.c contracts.h
	$(CC) $(CFLAGS) -fPIC -shared libvariant2.c -o $@

# -L. нужен линковщику при сборке, $ORIGIN нужен загрузчику при запуске.
program1: program1.c input.c input.h contracts.h libvariant1.so
	$(CC) $(CFLAGS) program1.c input.c -o $@ -L. -lvariant1 -Wl,-rpath,'$$ORIGIN'

# При сборке program2 линкуем функции загрузчика, а пути к .so есть в коде.
program2: program2.c input.c input.h contracts.h
	$(CC) $(CFLAGS) program2.c input.c -o $@ -ldl

clean:
	rm -f libvariant1.so libvariant2.so program1 program2
