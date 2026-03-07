#include <stdlib.h>
#include <string.h>
#include "modes.h"




int modeLogs(int argc, char** argv) {
    if (argc<2) return 1;
    logData();
    return 0*argc+argv[0][0]*0;
}

int modeInfo(int argc, char** argv) {
    if (argc<3) return 1;

    FILE* fptrIn = fopen(argv[2], "r");
    if (!fptrIn) return 1;

    int ret = printMWVinfo(fptrIn);
    fclose(fptrIn);
    return ret;
}

int modeGenerate(int argc, char** argv) {
    if (argc<4) return 1;

    FILE* fptrIn = fopen(argv[2], "rb");
    if (!fptrIn) return 1;

    FILE* fptrOut = fopen(argv[3], "wb");
    if (!fptrOut) {
        fclose(fptrIn);
        return 1;
    }

    int showUI=0, showProgressBar=0;
    int* options[] = {&showUI, &showProgressBar};
    char* optionStr[] = {"-ui", "-pb"};
    int len = sizeof(options)/sizeof(int*);
    if (argc>4) {
        for (int i=4; i<argc; i++) {
            for (int j=0; j<len; j++) {
                if (!strcmp(argv[i], optionStr[j])) *(options[j])=1;
            }
        }
    }

    readMWVandGenerate(fptrIn, fptrOut, showUI, showProgressBar);

    fclose(fptrOut);
    fclose(fptrIn);
    return 0;
}