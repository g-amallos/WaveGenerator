#include "phonemes.h"
#include <string.h>
#include "wave.h"



/*
PhonemeString convertStringToPhonemes(char* str) {
    int size=0;
    PhonemeString ret;
    //enum PhonemeSymbol arr = malloc()
    return ret;
}*/

enum PhonemeTypes getPhonemeTypeSignature(enum PhonemeSymbol ps) {
    return Phonemes[ps].type;
}

double getDurationForPhoneme(enum PhonemeSymbol* psarr, int size, int idx) {
    enum PhonemeTypes j=(idx+1<size)?Phonemes[psarr[idx]].type:PT_NONE;
    enum PhonemeTypes i=(idx<size)?Phonemes[psarr[idx]].type:PT_NONE;
    return PhonemeTypeSignatures[i].durations[j];
}

double getInterpolationForPhoneme(enum PhonemeSymbol* psarr, int size, int idx) {
    enum PhonemeTypes j=(idx+1<size)?Phonemes[psarr[idx]].type:PT_NONE;
    enum PhonemeTypes i=(idx<size)?Phonemes[psarr[idx]].type:PT_NONE;
    return PhonemeTypeSignatures[i].interpolations[j];
}

double getDurationForPhonemePhrase(PhonemeString pstr, double rate) {
    double dur=0;
    int i=0;
    while (i<pstr.size) {
        dur += getDurationForPhoneme(pstr.pstr, pstr.size, i++);
    }
    return dur*1/rate;
}


int generateWAVforStr(FILE* fptr, char* str, double rate) {
    if (!fptr) return 1;
    enum PhonemeSymbol arr[] = {PS_Y, PS_U, PS_Q, PS_A, PS_R, PS_Q, PS_M, PS_A, PS_I, PS_Q, PS_O, PS_N, PS_L, PS_I, PS_Q, PS_M, PS_E, PS_M, PS_O, PS_R, PS_I, PS_Q};
    PhonemeString pstr = {sizeof(arr)/sizeof(enum PhonemeSymbol), &(arr[0])};

    double duration = getDurationForPhonemePhrase(pstr, 1.0), t, dt=0*(*str), invSR=1.0/44100, rateInv=1.0/rate, lrp, ret;
    double curDur = rateInv*getDurationForPhoneme(pstr.pstr, pstr.size, 0), curInterp=getInterpolationForPhoneme(pstr.pstr, pstr.size, 0);
    int samples = (int)(44100*duration), idx=0;
    

    InterpolationPhoneme iph;
    iph.phase = 0;
    iph.src1 = (0<pstr.size?pstr.pstr[0]:PS_Q);
    iph.src2 = (1<pstr.size?pstr.pstr[1]:PS_Q);


    writeHeader(fptr, 44100, 0, 16, samples);

    printf("Duration: %g, samples: %d\n", duration, samples);


    for (int i=0; i<samples; i++) {
        t=i/44100.0;
        dt+=invSR;

        while (dt>curDur) {
            dt-=curDur;
            curDur = rateInv*getDurationForPhoneme(pstr.pstr, pstr.size, ++idx);
            curInterp = getInterpolationForPhoneme(pstr.pstr, pstr.size, idx);
            iph.src1 = (idx<pstr.size?pstr.pstr[idx]:PS_Q);
            iph.src2 = (idx+1<pstr.size?pstr.pstr[idx+1]:PS_Q);
            if (iph.src1 == PS_Q || Phonemes[iph.src1].type==PT_PLOSIVE) iph.phase=0;
        }

        if (dt/curDur<1-curInterp) lrp=0;
        else lrp = (dt/curDur-(1-curInterp))/curInterp;
        iph.interpolation = lrp;
        iph.dt = dt;
        ret = INT16_MAX*getSampleForPhoneme(&iph, 440*exp2((48-69+3*sin(t*4.5))/12.0), dt, invSR, curDur);
        writeSampleValue(fptr, 16, ret);
    }

    return 0;
}