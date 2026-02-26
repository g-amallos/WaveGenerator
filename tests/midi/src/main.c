#include <stdio.h>
#include <stdlib.h>
#include "parser.h"





int main(int argc, char** argv) {

    if (argc<2) {
        fprintf(stderr, "Expecting midi filepath as 1st argument\n");
        return 1;
    }

    FILE* fptr = fopen(argv[1], "r");
    if (!fptr) {
        fprintf(stderr, "There was an error opening the file `%s`\n", argv[1]);
        return 1;
    }

    int ret = parseMidiFile(fptr);
    

    fclose(fptr);

    return 0*ret;
}