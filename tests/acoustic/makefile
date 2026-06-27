CC = gcc
CFLAGS = -static -Wall -Wextra -Werror -pedantic -O3
LDFLAGS = $(CFLAGS)
TARGET ?= acoustic
all: $(TARGET)

acoustic: src/o/acoustic.o src/o/wave.o src/o/karplus.o src/o/deterministic.o
	$(CC) $(LDFLAGS) $^ -o $@ -lm


src/o/acoustic.o: src/acoustic.c src/wave.h src/karplus.h src/deterministic.h
	mkdir -p src/o
	$(CC) $(CFLAGS) -c $< -o $@ -lm


src/o/wave.o: src/wave.c src/wave.h
	mkdir -p src/o
	$(CC) $(CFLAGS) -c $< -o $@

src/o/karplus.o: src/karplus.c src/karplus.h
	mkdir -p src/o
	$(CC) $(CFLAGS) -c $< -o $@

src/o/deterministic.o: src/deterministic.c src/deterministic.h
	mkdir -p src/o
	$(CC) $(CFLAGS) -c $< -o $@


clean:
	rm -f o/*.o
	rm -f acoustic