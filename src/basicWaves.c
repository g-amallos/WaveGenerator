//#include <stdlib.h>
#include <math.h>
#include "instruments.h"

#ifndef M_TAU
#define M_TAU 6.2831853071795
#endif

#ifndef M_INV_TAU
#define M_INV_TAU 0.1591549430918
#endif

double noteToFreq(double note) {
    return 440*exp2((note-69)/12.0);
}




double waveSine(double note, double inverseSampleRate, double* phase) {
    double freq = noteToFreq(note);
    double ret = sin(*phase);
    updatePhase(phase, freq, inverseSampleRate);
    return ret;
}

double waveSquare(double note, double inverseSampleRate, double* phase) {
    double freq = noteToFreq(note);
    double ret = fmod(*phase*M_INV_TAU, 1.0)>0.5?1:-1;
    updatePhase(phase, freq, inverseSampleRate);
    return ret;
}

double waveTriangle(double note, double inverseSampleRate, double* phase) {
    double freq = noteToFreq(note);
    double ph = fmod(*phase*M_INV_TAU-0.25, 1.0);
    double ret = ph<0.5?1-4*ph:-3+4*ph;
    updatePhase(phase, freq, inverseSampleRate);
    return ret;
}

double waveSawtooth(double note, double inverseSampleRate, double* phase) {
    double freq = noteToFreq(note);
    double ph = fmod(*phase*M_INV_TAU-0.25, 1.0);
    double ret = -1+2*ph;
    updatePhase(phase, freq, inverseSampleRate);
    return ret;
}

double wave0(double note, double inverseSampleRate, double* phase) {
    updatePhase(phase, noteToFreq(note), inverseSampleRate);
    return 0;
}