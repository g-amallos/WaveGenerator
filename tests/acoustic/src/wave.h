#ifndef H_WAVE
#define H_WAVE

#include <stdint.h>
#include <stdio.h>

void writeHeader(FILE* fptr, int sampleRate, int stereo, int bitsPerSample, int samples);
void writeSampleValue(FILE* fptr, int bitsPerSample, double val);

#endif