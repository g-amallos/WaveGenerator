#ifndef H_MODES
#define H_MODES

#include <stdio.h>
#include <stdint.h>
#include "mwvParser.h"


// Used in modes.c, declared in other files
int printMWVinfo(FILE* fptrIn);
int readMWVandGenerate(FILE*, FILE*, int, int);
void logData(void);
int readInMemoryMWVandGenerate(mwvObject*, FILE*, int, int);

int modeLogs(int argc, char** argv);
int modeInfo(int argc, char** argv);
int modeGenerate(int argc, char** argv);
int modeConvert(int argc, char** argv);
int modeRender(int argc, char** argv);


typedef struct {
    char* mode;
    int (*call)(int, char**);
} ModeFuncElement;

typedef struct {
    uint8_t debug;
    uint8_t logs;
    uint8_t errors;
} LogsParams;

typedef struct MidiData MidiData;
MidiData* parseMidiFile(FILE* fptr, LogsParams logsp);
int loadConversionSettings(const char* file);
int convertToMWV(MidiData* md, const char* filename, uint32_t quality, double rate, int ui, mwvObject** objTarget, LogsParams logsp);


#endif