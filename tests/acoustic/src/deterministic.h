#ifndef H_DETERMINISTIC
#define H_DETERMINISTIC

#include <math.h>

#define M_TAU 6.2831853071795
#define M_INV_TAU 0.1591549430918

typedef struct {
    double perc;
    double in;
    double out;
} EnvelopeStruct;

double waveGuitarAcoustic(double note, double inverseSampleRate, double* phase, double dt);
double waveGuitarAcousticCurrent(double note, double inverseSampleRate, double* phase, EnvelopeStruct env);


#endif