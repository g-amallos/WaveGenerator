#ifndef H_PHONEMES
#define H_PHONEMES

#include <stdio.h>
#include "formants.h"

double getDurationForPhoneme(enum PhonemeSymbol* psarr, int size, int idx);
double getDurationForPhonemePhrase(PhonemeString pstr, double rate);
int generateWAVforStr(FILE* fptr, char* str, double rate);

#endif