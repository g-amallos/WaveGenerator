#ifndef H_INSTRUMENTS
#define H_INSTRUMENTS
#include <stdint.h>

#define M_TAU 6.2831853071795


typedef enum {
    W_NO_WAVE,
    W_TEST_WAVE,

    W_SINE,
    W_SQUARE,
    W_TRIANGLE,
    W_SAWTOOTH,

    W_PIANO_MID_2,
    W_PIANO_MID_3,
    W_PIANO_HIGH_2,
    W_ELECTRIC_PIANO_1,
    W_ELECTRIC_PIANO_2,

    W_GRAND_PIANO,
    W_HARPSICHORD,
    W_CHURCH_ORGAN,
    W_ROCK_ORGAN,
    W_ROCK_ORGAN_2,

    W_GUITAR_1,
    W_GUITAR_ACOUSTIC,
    W_GUITAR_ACOUSTIC_2,
    W_GUITAR_NYLON,
    W_GUITAR_CLEAN,
    W_ELECTRIC_GUITAR_1,
    W_ELECTRIC_GUITAR_2,
    W_ELECTRIC_GUITAR_3,

    W_VIOLIN_1,
    W_VIOLIN_2,
    W_VIOLIN_3,
    W_CELLO_1,
    W_CELLO_2,
    W_VIOLA,
    W_STRINGS_1,
    W_STRINGS_2,

    W_BRASS,
    W_TROMBONE,
    W_TROMBONE_HARD,
    W_TROMBONE_3,
    W_FRENCH_HORN,
    W_TRUMPET_1,
    W_TRUMPET_2,

    W_ACCORDION,
    W_MELODICA,

    W_BELLS,
    W_BELLS_2,
    W_GLOCKENSPIEL,
    W_MUSIC_BOX,
    W_VIBRAPHONE,
    W_XYLOPHONE,
    W_SYNTH_1,
    W_SYNTH_2,

    W_FLUTE_1,
    W_FLUTE_2,

    W_VOICE_1,
    W_VOICE_2,
    W_VOICE_3,
    W_VOICE_4,

    W_BASS_1,
    W_BASS_2,
    W_BASS_3,

    W_TEST_1,

    W_END
} Wave;


typedef enum {
    I_NO_INSTRUMENT,

    I_SINE,
    I_SQUARE,
    I_TRIANGLE,
    I_SAWTOOTH,
    
    I_GRAND_PIANO,
    I_HARPSICHORD,
    I_ELECTRIC_PIANO_1,
    I_ELECTRIC_PIANO_2,
    I_CHURCH_ORGAN,
    I_ROCK_ORGAN,

    I_ACOUSTIC_GUITAR,
    I_GUITAR_NYLON,
    I_CLEAN_GUITAR,
    I_PSYCHEDELIC_GUITAR,
    I_ELECTRIC_GUITAR,
    I_OVERDRIVEN_GUITAR,
    
    I_BASS_1,
    I_BASS_2,
    I_BASS_3,

    I_VIOLIN_1,
    I_VIOLA_1,
    I_CELLO_1,
    I_CELLO_2,
    I_CONTRABASS,
    I_STRINGS_1,
    I_STRINGS_2,
    I_PIZZICATO_STRINGS,

    I_TRUMPET_1,
    I_TRUMPET_2,
    I_TROMBONE,
    I_TROMBONE_HARD,
    I_FRENCH_HORN,
    I_BRASS,

    I_MELODICA,
    I_ACCORDION,

    I_BELLS,
    I_BELLS_2,
    I_MUSIC_BOX,
    I_GLOCKENSPIEL,
    I_VIBRAPHONE,
    I_XYLOPHONE,
    I_SYNTH_1,

    I_FLUTE_1,
    I_FLUTE_2,

    I_VOICE_1,
    I_VOICE_2,
    I_VOICE_3,
    I_VOICE_4,

    
    I_TEST_INSTRUMENT=254,
    I_DRUMS=255
} Instrument;

typedef enum {
    E_HOLD_LINEAR,
    E_HOLD_TRIGONOMETRIC,
    E_EXPONENTIAL_DECAY,
    E_EXPONENTIAL_SQUARED,
    E_CUBIC_DECAY,
    E_DROP_DECAY,
    E_HYPERBOLIC_DECAY,
    E_POLYNOMIAL_2,
    E_POLYNOMIAL_4,
    E_HIGH_MID_LOW_5,

    E_END
} Envelope;

typedef enum {
    D_NO_DRUM,
    D_KICK,
    D_SNARE,
    D_HIHAT,
    D_CYMBAL,
    D_TEST,
    D_END
} DrumSounds;


typedef struct {
    char* name;
    Wave wave;
    Envelope envelope;
    uint8_t easeInOut;
    double min;
    double max;
} InstrumentFont;


extern const InstrumentFont instruments[I_DRUMS+1];
extern const InstrumentFont drums[D_END];


double noteToFreq(double note);
void updatePhase(double* phase, double bfreq, double inverseSampleRate);

double waveSine(double note, double inverseSampleRate, double* phase);
double waveSquare(double note, double inverseSampleRate, double* phase);
double waveTriangle(double note, double inverseSampleRate, double* phase);
double waveSawtooth(double note, double inverseSampleRate, double* phase);
double wave0(double note, double inverseSampleRate, double* phase);


double waveWithPhase(double note, double sr, double* phase);

double waveElectricPiano1(double note, double inverseSampleRate, double* phase);
double wavePianoAuto(double note, double inverseSampleRate, double* phase);
double wavePiano1(double note, double inverseSampleRate, double* phase);
double waveElectricPiano2(double note, double inverseSampleRate, double* phase);
double waveGuitarNylon(double note, double inverseSampleRate, double* phase);
double waveSampleInstrument(double note, double inverseSampleRate, double* phase);
double waveOrgan(double note, double inverseSampleRate, double* phase);
double waveGlockenspiel(double note, double inverseSampleRate, double* phase);
double waveGuitar1(double note, double inverseSampleRate, double* phase);
double waveGuitarAcoustic(double note, double inverseSampleRate, double* phase);
double waveGuitarClean(double note, double inverseSampleRate, double* phase);
double waveSynth1(double note, double inverseSampleRate, double* phase);
double waveElectricGuitar1(double note, double inverseSampleRate, double* phase);
double waveElectricGuitar2(double note, double inverseSampleRate, double* phase);
double waveViolin1(double note, double inverseSampleRate, double* phase);
double waveViolin2(double note, double inverseSampleRate, double* phase);
double waveCello1(double note, double inverseSampleRate, double* phase);
double waveBass1(double note, double inverseSampleRate, double* phase);
double waveBass2(double note, double inverseSampleRate, double* phase);
double waveBass5(double note, double inverseSampleRate, double* phase);
double waveBells(double note, double inverseSampleRate, double* phase);
double waveCello3(double note, double inverseSampleRate, double* phase);
double waveViola(double note, double inverseSampleRate, double* phase);
double waveAccordion(double note, double inverseSampleRate, double* phase);
double waveMelodica(double note, double inverseSampleRate, double* phase);
double waveTrombone(double note, double inverseSampleRate, double* phase);
double waveFrenchHorn(double note, double inverseSampleRate, double* phase);
double waveTrumpet(double note, double inverseSampleRate, double* phase);
double waveFlute1(double note, double inverseSampleRate, double* phase);
double waveVoice1(double note, double inverseSampleRate, double* phase);
double waveVoice2(double note, double inverseSampleRate, double* phase);
double waveVibraphone(double note, double inverseSampleRate, double* phase);
double waveRockOrgan(double note, double inverseSampleRate, double* phase);
double waveTromboneHard(double note, double inverseSampleRate, double* phase);
double waveBrass(double note, double inverseSampleRate, double* phase);
double waveFlute2(double note, double inverseSampleRate, double* phase);
double waveHaspsichord(double note, double inverseSampleRate, double* phase);
double waveViolin3(double note, double inverseSampleRate, double* phase);
double waveTrombone3(double note, double inverseSampleRate, double* phase);
double waveRockOrgan2(double note, double inverseSampleRate, double* phase);
double waveXylophone(double note, double inverseSampleRate, double* phase);
double waveElectricGuitar4(double note, double inverseSampleRate, double* phase);
double waveGuitarAcoustic2(double note, double inverseSampleRate, double* phase);
double wavePianoMid2(double note, double inverseSampleRate, double* phase);
double waveTest1(double note, double inverseSampleRate, double* phase);
double waveBells2(double note, double inverseSampleRate, double* phase);
double waveMusicBox(double note, double inverseSampleRate, double* phase);
double waveStrings1(double note, double inverseSampleRate, double* phase);
double waveStrings2(double note, double inverseSampleRate, double* phase);
double waveVoice3(double note, double inverseSampleRate, double* phase);
double waveVoice4(double note, double inverseSampleRate, double* phase);
double waveTrumpet3(double note, double inverseSampleRate, double* phase);
double waveBass6(double note, double inverseSampleRate, double* phase);
double waveSynth2(double note, double inverseSampleRate, double* phase);
double wavePianoHigh2(double note, double inverseSampleRate, double* phase);
double wavePianoMid3(double note, double inverseSampleRate, double* phase);



double drum0(double perc, double dt);
double drum1(double perc, double dt);
double drumKick(double perc, double dt);
double drumSnare(double perc, double dt);
double drumHiHat(double perc, double dt);
double drumCymbal(double perc, double dt);
double drumTest1(double perc, double dt);


double drumEnvelopeKick(double perc, double dt);
double drumEnvelopeSnare(double perc, double dt);
double drumEnvelopeHiHat(double perc, double dt);
double drumEnvelopeCymbal(double perc, double dt);


extern double (*const waveLUT[])(double, double, double*);
extern double (*const drumLUT[])(double, double);
extern double (*const drumEnvelopeLUT[])(double, double);


double getEnvelopeValueForNote(Instrument inst, uint8_t note, double perc, double dt, double in, double out);
double getInstrumentWaveAndEnvelope(Instrument inst, double note, double perc, double dt, double in, double out, double inverseSampleRate, double* phase);

#endif