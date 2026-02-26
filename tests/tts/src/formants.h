#ifndef H_FORMANTS
#define H_FORMANTS

#include <stdio.h>
#include <stdlib.h>
#include <stdio.h>


#define M_TAU 6.2831853071795


enum PhonemeSymbol {
    PS_A,
    PS_E,
    PS_I,
    PS_O,
    PS_U,
    PS_UX,
    PS_AE,
    PS_OE,

    PS_L,
    PS_UH,
    PS_Y,
    PS_M,
    PS_N,
    PS_NG,

    PS_R,
    PS_H,
    PS_S,
    PS_G,
    PS_K,
    PS_P,
    PS_T,
    PS_D,
    PS_Q
};


enum PhonemeTypes {
    PT_VOWEL,
    PT_APPROXIMANT,
    PT_NASAL,
    PT_FRICATIVE,
    PT_PLOSIVE,
    PT_NONE
};


typedef struct {
    const enum PhonemeSymbol id;
    const char* sound;
    const enum PhonemeTypes type;
    float freqs[4];
    float bands[4];
    float amps[4];
} Phoneme;

typedef struct {
    int size;
    enum PhonemeSymbol* pstr;
} PhonemeString;

typedef struct {
    enum PhonemeTypes type;
    float freqs[4];
    float bands[4];
    float amps[4];
    double phases[4];
    double dt;
} LivePhoneme;

typedef struct {
    enum PhonemeSymbol src1;
    enum PhonemeSymbol src2;
    double interpolation;
    double phase;
    double dt;
} InterpolationPhoneme;

typedef struct {
    //enum PhonemeSymbol id;
    enum PhonemeTypes type;
    double durations[PT_NONE+1];            // Relative
    double interpolations[PT_NONE+1];
} PhonemeTypeSignature;


extern Phoneme Phonemes[PS_Q+1];
extern PhonemeTypeSignature PhonemeTypeSignatures[PT_NONE+1];

void copyPhonemeTo(LivePhoneme* lvph, enum PhonemeSymbol src);
void lerpPhonemeTo(LivePhoneme* lvph, enum PhonemeSymbol src1, enum PhonemeSymbol src2, double t);
double oldUpdatePhoneme(LivePhoneme* lph, double f0, double inverseSampleRate);
double updatePhoneme(LivePhoneme* lph, double f0, double current_time, double inverseSampleRate);
double getSampleForPhoneme(InterpolationPhoneme* iph, double f0, double dt, double inverseSampleRate, double phonemeDuration);

#endif