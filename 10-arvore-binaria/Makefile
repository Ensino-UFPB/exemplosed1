CC     = gcc
CFLAGS = -Wall -Wextra -std=c11

teste: ArvoreBinaria.o main.o
	$(CC) $(CFLAGS) -o teste ArvoreBinaria.o main.o

ArvoreBinaria.o: ArvoreBinaria.c ArvoreBinaria.h
	$(CC) $(CFLAGS) -c ArvoreBinaria.c

main.o: main.c ArvoreBinaria.h
	$(CC) $(CFLAGS) -c main.c

clean:
	rm -f *.o teste
