#ifndef H_WAVE
#define H_WAVE

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <math.h>


void writeHeader(FILE* fptr, int sampleRate, int stereo, int bitsPerSample, int samples);
void writeSampleValue(FILE* fptr, int bitsPerSample, double val);



#endif