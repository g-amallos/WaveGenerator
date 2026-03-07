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
    putchar('\n');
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
    if (showUI) putchar('\n');
    readMWVandGenerate(fptrIn, fptrOut, showUI, showProgressBar);

    fclose(fptrOut);
    fclose(fptrIn);
    return 0;
}

int modeConvert(int argc, char** argv) {
    if (argc<4) return 1;

    if (argc<3) {
        fprintf(stderr, "Expecting midi filepath as 1st argument and mwv filepath as 2nd (3rd can be a float `rate`)\n");
        return 1;
    }

    double rate = 1.0;
    int ui=0;
    char* settings = NULL;
    void* options[] = {&rate, &settings, &ui};
    char* optionsFlags[] = {"-rate", "-settings", "-ui"};
    int i=4, len=sizeof(optionsFlags)/sizeof(char*);
    while (i<argc) {
        for (int j=0; j<len; j++) {
            if (!(strcmp(argv[i], optionsFlags[j]))) {
                switch (j) {
                case 0:
                    i++;
                    *((double*)(options[j])) = atof(argv[i]);
                    break;
                case 1:
                    i++;
                    *((char**)(options[j])) = argv[i];
                    break;
                case 2:
                    *((int*)(options[j])) = 1;
                    break;
                default:
                    break;
                }
                break;
            }
        }
        i++;
    }
    if (rate<=0 || rate>=30) {
        fprintf(stderr, "Argument `rate` should be  0 < rate < 30\n");
        return 1;
    }

    loadConversionSettings("conversion.set");
    if (settings) {
        i=loadConversionSettings(settings);
        if (i) {
            fprintf(stderr, "Argument `-settings` filepath is incorrect. Cannot parse `%s`\n", settings);
            return 1;
        }
    }

    FILE* fptr = fopen(argv[2], "rb");
    if (!fptr) {
        fprintf(stderr, "There was an error opening the file `%s`\n", argv[2]);
        return 1;
    }
    LogsParams lp = {.logs=0, .errors=1, .debug=0};
    MidiData* md = parseMidiFile(fptr, lp);
    fclose(fptr);
    if (ui) putchar('\n');
    int ret = convertToMWV(md, argv[3], 500, rate, ui, NULL, lp);
    if (ui) printf("# -----------------------------------------------------  End Of Summary  ----------------------------------------------------- #\n\n");
    return ret;
}


int modeRender(int argc, char** argv) {
    if (argc<4) return 1;

    if (argc<3) {
        fprintf(stderr, "Expecting midi filepath as 1st argument and mwv filepath as 2nd (3rd can be a float `rate`)\n");
        return 1;
    }

    double rate = 1.0;
    int ui=0, pb=0;
    char* settings = NULL;
    void* options[] = {&rate, &settings, &ui, &pb};
    char* optionsFlags[] = {"-rate", "-settings", "-ui", "-pb"};
    int i=4, len=sizeof(optionsFlags)/sizeof(char*);
    while (i<argc) {
        for (int j=0; j<len; j++) {
            if (!(strcmp(argv[i], optionsFlags[j]))) {
                switch (j) {
                case 0:
                    i++;
                    *((double*)(options[j])) = atof(argv[i]);
                    break;
                case 1:
                    i++;
                    *((char**)(options[j])) = argv[i];
                    break;
                case 2:
                    *((int*)(options[j])) = 1;
                    break;
                case 3:
                    *((int*)(options[j])) = 1;
                    break;
                default:
                    break;
                }
                break;
            }
        }
        i++;
    }
    if (rate<=0 || rate>=30) {
        fprintf(stderr, "Argument `rate` should be  0 < rate < 30\n");
        return 1;
    }

    loadConversionSettings("conversion.set");
    if (settings) {
        i=loadConversionSettings(settings);
        if (i) {
            fprintf(stderr, "Argument `-settings` filepath is incorrect. Cannot parse `%s`\n", settings);
            return 1;
        }
    }

    FILE* fptr = fopen(argv[2], "rb");
    if (!fptr) {
        fprintf(stderr, "There was an error opening the file `%s`\n", argv[2]);
        return 1;
    }
    LogsParams lp = {.logs=0, .errors=1, .debug=0};
    MidiData* md = parseMidiFile(fptr, lp);
    fclose(fptr);

    mwvObject* obj = NULL;
    if (ui) putchar('\n');
    int ret = convertToMWV(md, NULL, 500, rate, ui, &obj, lp);
    if (ret) {
        fprintf(stderr, "There was an issue with the MIDI-to-MWV conversion\n");
        return ret;
    }

    fptr = fopen(argv[3], "wb");
    if (!fptr) {
        fprintf(stderr, "There was an error opening the file `%s`\n", argv[3]);
        return 1;
    }
    return readInMemoryMWVandGenerate(obj, fptr, ui, pb);
}