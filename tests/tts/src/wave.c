#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include "formants.h"
#include <math.h>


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

    double invSR = 1.0/44100, ret, t;
    
    //enum PhonemeSymbol interpolation[] = {PS_H, PS_E, PS_L, PS_O, PS_U, PS_Q};
    //enum PhonemeSymbol interpolation[] = {PS_E, PS_Y, PS_O, PS_Q, PS_L, PS_E, PS_O, PS_Q};
    //enum PhonemeSymbol interpolation[] = {PS_A, PS_Q, PS_E, PS_Q, PS_I, PS_Q, PS_O, PS_Q, PS_U, PS_Q};
    //enum PhonemeSymbol interpolation[] = {PS_M, PS_A, PS_N, PS_Q, PS_N, PS_E, PS_I, PS_M, PS_Q, PS_L, PS_E, PS_I, PS_N, PS_Q};

    // Trying to say "You are my only memory"
    enum PhonemeSymbol interpolation[] = {PS_Y, PS_U, PS_Q, PS_A, PS_R, PS_Q, PS_M, PS_A, PS_I, PS_Q, PS_O, PS_N, PS_L, PS_I, PS_Q, PS_M, PS_E, PS_M, PS_O, PS_R, PS_I, PS_Q};

    double vocDur = 0.2, easePerc=0.5, lrp, dt;
    double duration = vocDur*sizeof(interpolation)/sizeof(enum PhonemeSymbol);
    int samples = (int)(duration*44100);
    int temp, idx1=-1, idx2, maxIdx = sizeof(interpolation)/sizeof(enum PhonemeSymbol)-1, firstPhonemeSample=0;
    InterpolationPhoneme iph;
    iph.phase = 0;

    writeHeader(fptr, 44100, 0, 16, samples);

    for (int i=0; i<samples; i++) {
        t=i/44100.0;
        temp = (int)(t/vocDur);
        if (temp!=idx1) {
            idx1=temp;
            firstPhonemeSample=1;
        } else firstPhonemeSample=0;
        idx2 = idx1+(idx1<maxIdx);
        dt=t-idx1*vocDur;
        if (t/vocDur-idx1<1-easePerc) lrp=0;
        else lrp = ((t/vocDur)-idx1-(1-easePerc))/easePerc;

        iph.src1 = interpolation[idx1];
        if (iph.src1 == PS_Q || (Phonemes[iph.src1].type==PT_PLOSIVE && firstPhonemeSample)) iph.phase=0;
        iph.src2 = interpolation[idx2];
        iph.interpolation = lrp;
        // 440*exp2((48-69+3*sin(t*4))/12.0)
        ret = INT16_MAX*getSampleForPhoneme(&iph, 440*exp2((48-69+3*sin(t*4.5))/12.0), dt, invSR, vocDur);    // Changing pitch as we talk, though doesn't sound too human
        writeSampleValue(fptr, 16, ret);
    }

    fclose(fptr);
    return 0;
}