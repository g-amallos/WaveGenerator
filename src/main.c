#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "modes.h"



int main(int argc, char** argv) {
    if (argc<2) return 1;

    ModeFuncElement modes[] = {{"logs", modeLogs}, {"info", modeInfo}, {"generate", modeGenerate}, {"convert", modeConvert}, {"render", modeRender}};
    int size = (int)(sizeof(modes)/sizeof(ModeFuncElement));

    for (int i=0; i<size; i++) {
        if (!strcmp(modes[i].mode, argv[1])) {
            return (modes[i].call)(argc, argv);
        }
    }
    
    fprintf(stderr, "Unknown mode `%s`\n", argv[1]);
    return 1;
}