#include "ui.h"

void hideCursor() {
    printf("\033[?25l");
}

void showCursor() {
    printf("\033[?25h\n");
}

void flushStdout() {
    fflush(stdout);
}

void initProgressBar(UI_ProgressBar* pb, uint16_t totalLen, char fill, char empty, char left, char right) {
    if (!pb) return;
    pb->totalLen = totalLen;
    pb->curLen = 0;
    pb->perc = 0;
    pb->fill = fill;
    pb->empty = empty;
    pb->left = left;
    pb->right = right;
}


void printProgressBar(UI_ProgressBar* pb) {
    if (!pb) return;

    printf("\r\033[K");

    putchar(pb->left);
    for (uint16_t i=0; i<pb->totalLen; i++) {
        if (i<pb->curLen) putchar(pb->fill);
        else putchar(pb->empty);
    }
    putchar(pb->right);
    printf("    %6.2f%%", 100*pb->perc);
}

void updateProgressBar(UI_ProgressBar* pb, float perc) {
    if (!pb) return;
    pb->perc = perc;
    pb->curLen = (uint16_t)(perc*pb->totalLen);
}


