#include <stdlib.h>
#include <stdio.h>
#include <string.h>


int readMWVandGenerate(FILE*, FILE*, int, int);
void logData(void);


int main(int argc, char** argv) {
    if (argc<2) return 1;

    if (!strcmp(argv[1], "logs")) logData();

    else if (!strcmp(argv[1], "generate")) {      // ./wavgen -i export.mwv test.wav
        if (argc<4) return 1;

        FILE* fptrIn = fopen(argv[2], "r");
        if (!fptrIn) return 1;

        FILE* fptrOut = fopen(argv[3], "w");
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
    }


    return 0;
}