#ifndef H_ENVELOPES
#define H_ENVELOPES


typedef struct {
    double perc;
    double in;
    double out;
} EnvelopeStruct;

double envelopeExponential(EnvelopeStruct);
double envelopeHoldLinear(EnvelopeStruct);
double envelopeHoldTrig(EnvelopeStruct);
double envelopeExpSquared(EnvelopeStruct);
double envelopeCube(EnvelopeStruct);
double envelopeDrop(EnvelopeStruct);
double envelopeHyperbolic(EnvelopeStruct);
double envelopePolynomial2(EnvelopeStruct);
double envelopePolynomial4(EnvelopeStruct);
double envelopeHighMidLow5(EnvelopeStruct env);


extern double (*const envelopeLUT[])(EnvelopeStruct);

#endif
