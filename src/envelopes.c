#include "envelopes.h"
#include <math.h>

#ifndef M_PI    // Only added because the IDE shows a warning
#define M_PI 3.141592653589
#endif


double lerp(double a, double b, double t) {
    if (t<=0) return a;
    if (t>=1) return b;
    return a+(b-a)*t;
}

double easeSine2(double t) {
    t = lerp(0, 1, t)*M_PI/2;
    double s = sin(t);
    return s*s;
}

double envelopeExponential(EnvelopeStruct env) {
    if (env.perc<0 || env.perc>=1) return 0;
    return exp2(-10*env.perc);
}

double envelopeHoldLinear(EnvelopeStruct env) {
    if (env.perc<0 || env.perc>1) return 0;
    if (env.perc<env.in) return env.perc/env.in;
    if (env.perc>1-env.out) return (1-env.perc)/env.out;
    return 1;
}

double envelopeHoldTrig(EnvelopeStruct env) {
    return easeSine2(envelopeHoldLinear(env));
}

double envelopeExpSquared(EnvelopeStruct env) {
    double s1 = 3*(exp2(env.perc)-1);
    return exp2(-s1*s1);
}

double envelopeCube(EnvelopeStruct env) {
    return (1-env.perc)*(1-env.perc)*(1-env.perc);
}

double envelopeDrop(EnvelopeStruct env) {
    if (env.perc<0 || env.perc>1.0) return 0;
    return 1.0-sqrt(env.perc*(2-env.perc));
}

double envelopeHyperbolic(EnvelopeStruct env) {
    if (env.perc<0 || env.perc>1.0) return 0;
    return 0.75/(env.perc+0.5)-0.5;
}

double envelopePolynomial2(EnvelopeStruct env) {
    if (env.perc<0 || env.perc>1.0) return 0;
    return 1-env.perc*env.perc;
}

double envelopePolynomial4(EnvelopeStruct env) {
    if (env.perc<0 || env.perc>1.0) return 0;
    return 1-env.perc*env.perc*env.perc*env.perc;
}

double envelopeHighMidLow5(EnvelopeStruct env) {
    if (env.perc<0 || env.perc>1.0) return 0;
    double s = 0.5-env.perc;
    return s*s*s*s*s*16+0.5;
}