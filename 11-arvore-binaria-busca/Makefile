CC     = gcc
CFLAGS = -Wall -Wextra -std=c11

teste: ArvoreBusca.o main.o
	$(CC) $(CFLAGS) -o teste ArvoreBusca.o main.o

ArvoreBusca.o: ArvoreBusca.c ArvoreBusca.h
	$(CC) $(CFLAGS) -c ArvoreBusca.c

main.o: main.c ArvoreBusca.h
	$(CC) $(CFLAGS) -c main.c

clean:
	rm -f *.o teste
