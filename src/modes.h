#ifndef H_MODES
#define H_MODES

#include <stdio.h>


// Used in modes.c, declared in other files
int printMWVinfo(FILE* fptrIn);
int readMWVandGenerate(FILE*, FILE*, int, int);
void logData(void);


int modeLogs(int argc, char** argv);
int modeInfo(int argc, char** argv);
int modeGenerate(int argc, char** argv);


typedef struct {
    char* mode;
    int (*call)(int, char**);
} ModeFuncElement;



#endif