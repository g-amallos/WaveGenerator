#include "wave.h"
#include "formants.h"
#include "phonemes.h"



void writeHeader(FILE* fptr, int sampleRate, int stereo, int bitsPerSample, int samples) {
    uint8_t header[44] = {'R', 'I', 'F', 'F',   0, 0, 0, 0,   'W', 'A', 'V', 'E',   'f', 'm', 't', ' ',   16, 0, 0, 0,   1, 0,   0, 0,   0, 0, 0, 0,   0, 0, 0, 0,   0, 0,   0, 0,   'd', 'a', 't', 'a',   0, 0, 0, 0};
    uint8_t monoStereo = (stereo)?2:1;
    uint32_t dataSize = (bitsPerSample/8)*monoStereo*samples; 
    uint32_t sizeOfFile = dataSize+36;
    uint32_t bytesPerSec = sampleRate*monoStereo*(bitsPerSample>>3);
    uint8_t blockAlign = monoStereo*(bitsPerSample>>3);

    int i;
    for (i=0; i<4; i++) header[4+i] = (uint8_t)(((sizeOfFile >> (8*i))&0xFF));
    for (i=0; i<2; i++) header[22+i] = (uint8_t)(((monoStereo >> (8*i))&0xFF));
    for (i=0; i<4; i++) header[24+i] = (uint8_t)(((sampleRate >> (8*i))&0xFF));
    for (i=0; i<4; i++) header[28+i] = (uint8_t)(((bytesPerSec >> (8*i))&0xFF));
    for (i=0; i<2; i++) header[32+i] = (uint8_t)(((blockAlign >> (8*i))&0xFF));
    for (i=0; i<2; i++) header[34+i] = (uint8_t)(((bitsPerSample >> (8*i))&0xFF));
    for (i=0; i<4; i++) header[40+i] = (uint8_t)(((dataSize >> (8*i))&0xFF));

    for (int i=0; i<44; i++) fputc((int)(header[i]), fptr);
}

void writeSampleValue(FILE* fptr, int bitsPerSample, double val) {
    if (bitsPerSample==8) {
        uint8_t conv=0;
        if (val>127) conv=255;
        else if (val<-128) conv=0;
        else conv=(uint8_t)(val-128);
        fputc(conv, fptr);
    } else if (bitsPerSample==16) {
        int16_t conv=0;
        if (val>32767) conv=32767;
        else if (val<-32768) conv=-32768;
        else conv=(int16_t)val;
        fputc(conv&0xFF, fptr);
        fputc(((conv>>8)&0xFF), fptr);
    }
}




int main() {

    FILE* fptr = fopen("test.wav", "w");
    if (!fptr) return 1;

    generateWAVforStr(fptr, "This string doesn't do anything for now", 1.0);    
    
    fclose(fptr);
    return 0;
}