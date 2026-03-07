#include <stdio.h>
#include <stdlib.h>
#include "parser.h"
#include "handler.h"


int loadConversionSettings(const char* file);


int main(int argc, char** argv) {

    if (argc<3) {
        fprintf(stderr, "Expecting midi filepath as 1st argument and mwv filepath as 2nd (3rd can be a float `rate`)\n");
        return 1;
    }

    double rate = 1.0;
    if (argc>3) {
        rate = atof(argv[3]);
        if (rate<=0 || rate>=30) {
            fprintf(stderr, "3rd argument should be `rate`: 0<rate<30\n");
            return 1;
        }
    }

    loadConversionSettings("conversion.set");

    FILE* fptr = fopen(argv[1], "rb");
    if (!fptr) {
        fprintf(stderr, "There was an error opening the file `%s`\n", argv[1]);
        return 1;
    }

    LogsParams logsp = {.logs=0, .errors=1, .debug=1};
    MidiData* md = parseMidiFile(fptr, logsp);
    fclose(fptr);

    int ret = convertToMWV(md, argv[2], 500, rate, logsp);

    return ret;
}