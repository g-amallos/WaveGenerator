CC = gcc
CFLAGS = -static -Wall -Wextra -Werror -pedantic -O3
LDFLAGS = $(CFLAGS)
TARGET ?= wavgen
all: $(TARGET)

wavgen: src/o/drums.o src/o/waveHandler.o src/o/main.o src/o/basicWaves.o src/o/envelopes.o src/o/mwvParser.o src/o/instruments.o src/o/init.o src/o/logs.o src/o/ui.o src/o/modes.o src/o/midiConversion.o src/o/midiHandler.o src/o/midiParser.o
	$(CC) $(LDFLAGS) $^ -o $@ -lm


src/o/init.o: src/init.c src/instruments.h src/envelopes.h src/midiHandler.h src/midiParser.h
	mkdir -p src/o
	$(CC) $(CFLAGS) -c $< -o $@

src/o/logs.o: src/logs.c src/instruments.h src/envelopes.h src/mwvParser.h
	mkdir -p src/o
	$(CC) $(CFLAGS) -c $< -o $@

src/o/envelopes.o: src/envelopes.c src/envelopes.h
	mkdir -p src/o
	$(CC) $(CFLAGS) -c $< -o $@

src/o/instruments.o: src/instruments.c src/instruments.h
	mkdir -p src/o
	$(CC) $(CFLAGS) -c $< -o $@

src/o/drums.o: src/drums.c src/instruments.h
	mkdir -p src/o
	$(CC) $(CFLAGS) -c $< -o $@

src/o/mwvParser.o: src/mwvParser.c src/mwvParser.h src/instruments.h
	mkdir -p src/o
	$(CC) $(CFLAGS) -c $< -o $@

src/o/basicWaves.o: src/basicWaves.c src/instruments.h
	mkdir -p src/o
	$(CC) $(CFLAGS) -c $< -o $@

src/o/waveHandler.o: src/waveHandler.c src/instruments.h src/envelopes.h src/mwvParser.h src/ui.h
	mkdir -p src/o
	$(CC) $(CFLAGS) -c $< -o $@

src/o/main.o: src/main.c src/modes.h
	mkdir -p src/o
	$(CC) $(CFLAGS) -c $< -o $@

src/o/ui.o: src/ui.c src/ui.h
	mkdir -p src/o
	$(CC) $(CFLAGS) -c $< -o $@

src/o/modes.o: src/modes.c src/modes.h
	mkdir -p src/o
	$(CC) $(CFLAGS) -c $< -o $@

src/o/midiConversion.o: src/midiConversion.c src/midiHandler.h src/midiParser.h src/instruments.h
	mkdir -p src/o
	$(CC) $(CFLAGS) -c $< -o $@

src/o/midiHandler.o: src/midiHandler.c src/midiHandler.h src/midiParser.h src/mwvParser.h
	mkdir -p src/o
	$(CC) $(CFLAGS) -c $< -o $@

src/o/midiParser.o: src/midiParser.c src/midiParser.h
	mkdir -p src/o
	$(CC) $(CFLAGS) -c $< -o $@


clean:
	rm -f o/*.o
	rm -f wavgen