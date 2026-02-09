#ifndef H_UI
#define H_UI

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>


typedef struct {
    uint16_t totalLen;
    uint16_t curLen;
    float perc;

    char fill;
    char empty;
    char left;
    char right;
} UI_ProgressBar;


void initProgressBar(UI_ProgressBar* pb, uint16_t totalLen, char fill, char empty, char left, char right);
void printProgressBar(UI_ProgressBar* pb);
void updateProgressBar(UI_ProgressBar* pb, float perc);
void hideCursor();
void showCursor();
void flushStdout();

#endif