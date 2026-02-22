#include "instruments.h"
#include "envelopes.h"
#include <stdio.h>


double (*const waveLUT[])(double, double, double*) = {
    [W_NO_WAVE] = wave0,
    [W_TEST_WAVE] = wave0,
    [W_SINE] = waveSine,
    [W_SQUARE] = waveSquare,
    [W_TRIANGLE] = waveTriangle,
    [W_SAWTOOTH] = waveSawtooth,
    [W_ELECTRIC_PIANO_1] = waveElectricPiano1,
    [W_ELECTRIC_PIANO_2] = waveElectricPiano2,
    [W_PIANO_MID_2] = wavePianoMid2,
    [W_PIANO_MID_3] = wavePianoMid3,
    [W_PIANO_HIGH_2] = wavePianoHigh2,
    [W_GRAND_PIANO] = wavePianoAuto,
    [W_HARPSICHORD] = waveHaspsichord,
    [W_CHURCH_ORGAN] = waveOrgan,
    [W_ROCK_ORGAN] = waveRockOrgan,
    [W_ROCK_ORGAN_2] = waveRockOrgan2,
    [W_GUITAR_1] = waveGuitar1,
    [W_GUITAR_ACOUSTIC] = waveGuitarAcoustic,
    [W_GUITAR_ACOUSTIC_2] = waveGuitarAcoustic2,
    [W_GUITAR_NYLON] = waveGuitarNylon,
    [W_GUITAR_CLEAN] = waveGuitarClean,
    [W_ELECTRIC_GUITAR_1] = waveElectricGuitar1,
    [W_ELECTRIC_GUITAR_2] = waveElectricGuitar2,
    [W_ELECTRIC_GUITAR_3] = waveElectricGuitar4,
    [W_VIOLIN_1] = waveViolin1,
    [W_VIOLIN_2] = waveViolin2,
    [W_VIOLIN_3] = waveViolin3,
    [W_CELLO_1] = waveCello1,
    [W_CELLO_2] = waveCello3,
    [W_VIOLA] = waveViola,
    [W_STRINGS_1] = waveStrings1,
    [W_STRINGS_2] = waveStrings2,
    [W_ACCORDION] = waveAccordion,
    [W_MELODICA] = waveMelodica,
    [W_TRUMPET_1] = waveTrumpet,
    [W_TRUMPET_2] = waveTrumpet3,
    [W_TROMBONE] = waveTrombone,
    [W_TROMBONE_HARD] = waveTromboneHard,
    [W_TROMBONE_3] = waveTrombone3,
    [W_BRASS] = waveBrass,
    [W_FRENCH_HORN] = waveFrenchHorn,
    [W_BELLS] = waveBells,
    [W_BELLS_2] = waveBells2,
    [W_MUSIC_BOX] = waveMusicBox,
    [W_GLOCKENSPIEL] = waveGlockenspiel,
    [W_VIBRAPHONE] = waveVibraphone,
    [W_XYLOPHONE] = waveXylophone,
    [W_SYNTH_1] = waveSynth1,
    [W_SYNTH_2] = waveSynth2,
    [W_BASS_1] = waveBass5,
    [W_BASS_2] = waveBass2,
    [W_BASS_3] = waveBass6,
    [W_VOICE_1] = waveVoice1,
    [W_VOICE_2] = waveVoice2,
    [W_VOICE_3] = waveVoice3,
    [W_VOICE_4] = waveVoice4,
    [W_FLUTE_1] = waveFlute1,
    [W_FLUTE_2] = waveFlute2,

    [W_TEST_1] = waveTest1
};


double (*const drumLUT[])(double, double) = {
    [D_NO_DRUM] = drum0,
    [D_KICK] = drumKick,
    [D_SNARE] = drumSnare,
    [D_HIHAT] = drumHiHat,
    [D_CYMBAL] = drumCymbal,
    [D_TEST] = drumTest1
};


double (*const drumEnvelopeLUT[])(double, double) = {
    [D_NO_DRUM] = drum0,
    [D_KICK] = drumEnvelopeKick,
    [D_SNARE] = drumEnvelopeSnare,
    [D_HIHAT] = drumEnvelopeHiHat,
    [D_CYMBAL] = drumEnvelopeCymbal,
    [D_TEST] = drum0,
};


double (*const envelopeLUT[])(EnvelopeStruct) = {
    envelopeHoldLinear,
    envelopeHoldTrig,
    envelopeExponential,
    envelopeExpSquared,
    envelopeCube,
    envelopeDrop,
    envelopeHyperbolic,
    envelopePolynomial2,
    envelopePolynomial4,
    envelopeHighMidLow5
};


const InstrumentFont instruments[I_DRUMS+1] = {
    [I_SINE] = {
        .name = "Sine wave",
        .wave = W_SINE,
        .envelope = E_HOLD_LINEAR,
        .easeInOut = 0x12,
        .min = 0.1,
        .max = 360
    },

    [I_SQUARE] = {
        .name = "Square wave",
        .wave = W_SQUARE,
        .envelope = E_HOLD_LINEAR,
        .easeInOut = 0x12,
        .min = 0.1,
        .max = 360
    },

    [I_TRIANGLE] = {
        .name = "Triangle wave",
        .wave = W_TRIANGLE,
        .envelope = E_HOLD_LINEAR,
        .easeInOut = 0x12,
        .min = 0.1,
        .max = 360
    },

    [I_SAWTOOTH] = {
        .name = "Sawtooth wave",
        .wave = W_SAWTOOTH,
        .envelope = E_HOLD_LINEAR,
        .easeInOut = 0x12,
        .min = 0.1,
        .max = 360
    },

    [I_GRAND_PIANO] = {
        .name = "Acoustic Grand Piano",
        .wave = W_GRAND_PIANO,
        .envelope = E_HYPERBOLIC_DECAY,
        .easeInOut = 0,
        .min = 0.35,
        .max = 60
    },

    [I_HARPSICHORD] = {
        .name = "Harpsichord",
        .wave = W_HARPSICHORD,
        .envelope = E_HYPERBOLIC_DECAY,
        .easeInOut = 0,
        .min = 0.2,
        .max = 40
    },

    [I_ELECTRIC_PIANO_1] = {
        .name = "Electric Piano 1",
        .wave = W_ELECTRIC_PIANO_1,
        .envelope = E_CUBIC_DECAY,
        .easeInOut = 0,
        .min = 0.2,
        .max = 360
    },

    [I_ELECTRIC_PIANO_2] = {
        .name = "Electric Piano 2",
        .wave = W_ELECTRIC_PIANO_2,
        .envelope = E_CUBIC_DECAY,
        .easeInOut = 0,
        .min = 0.2,
        .max = 360
    },

    [I_CHURCH_ORGAN] = {
        .name = "Church Organ",
        .wave = W_CHURCH_ORGAN,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x24,
        .min = 0.3,
        .max = 360
    },

    [I_ROCK_ORGAN] = {
        .name = "Rock Organ",
        .wave = W_ROCK_ORGAN,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x12,
        .min = 0.3,
        .max = 360
    },

    [I_VIBRAPHONE] = {
        .name = "Vibraphone",
        .wave = W_VIBRAPHONE,
        .envelope = E_DROP_DECAY,
        .easeInOut = 0,
        .min = 0.28,
        .max = 5
    },

    [I_XYLOPHONE] = {
        .name = "Xylophone",
        .wave = W_XYLOPHONE,
        .envelope = E_DROP_DECAY,
        .easeInOut = 0,
        .min = 0.1,
        .max = 3
    },

    [I_GLOCKENSPIEL] = {
        .name = "Glockenspiel",
        .wave = W_GLOCKENSPIEL,
        .envelope = E_DROP_DECAY,
        .easeInOut = 0,
        .min = 0.3,
        .max = 5
    },

    [I_BELLS] = {
        .name = "Bells 1",
        .wave = W_BELLS,
        .envelope = E_DROP_DECAY,
        .easeInOut = 0,
        .min = 0.32,
        .max = 5
    },

    [I_BELLS_2] = {
        .name = "Bells 2",
        .wave = W_BELLS_2,
        .envelope = E_DROP_DECAY,
        .easeInOut = 0,
        .min = 0.2,
        .max = 5
    },

    [I_MUSIC_BOX] = {
        .name = "Music Box",
        .wave = W_MUSIC_BOX,
        .envelope = E_DROP_DECAY,
        .easeInOut = 0,
        .min = 0.2,
        .max = 2.5
    },

    [I_VIOLIN_1] = {
        .name = "Violin",
        .wave = W_VIOLIN_2,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x12,
        .min = 0.18,
        .max = 360
    },

    [I_VIOLA_1] = {
        .name = "Viola",
        .wave = W_VIOLA,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x12,
        .min = 0.2,
        .max = 360
    },

    [I_CELLO_1] = {
        .name = "Cello 1",
        .wave = W_CELLO_1,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x12,
        .min = 0.22,
        .max = 360
    },

    [I_CELLO_2] = {
        .name = "Cello 2",
        .wave = W_CELLO_2,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x12,
        .min = 0.22,
        .max = 360
    },

    [I_STRINGS_1] = {
        .name = "Strings 1",
        .wave = W_STRINGS_1,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x12,
        .min = 0.2,
        .max = 360
    },

    [I_STRINGS_2] = {
        .name = "Strings 2",
        .wave = W_STRINGS_2,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x12,
        .min = 0.2,
        .max = 360
    },

    [I_GUITAR_NYLON] = {
        .name = "Acoustic Guitar (Nylon)",
        .wave = W_GUITAR_NYLON,
        .envelope = E_DROP_DECAY,
        .easeInOut = 0,
        .min = 0.18,
        .max = 20
    },// Acoustic Guitar

    [I_ACOUSTIC_GUITAR] = {
        .name = "Acoustic Guitar (Steel)",
        .wave = W_GUITAR_ACOUSTIC,
        .envelope = E_HYPERBOLIC_DECAY,
        .easeInOut = 0,
        .min = 0.18,
        .max = 60
    },

    [I_CLEAN_GUITAR] = {
        .name = "Electric Guitar (Clean)",
        .wave = W_GUITAR_CLEAN,
        .envelope = E_HYPERBOLIC_DECAY,
        .easeInOut = 0,
        .min = 0.18,
        .max = 60
    },

    [I_PSYCHEDELIC_GUITAR] = {
        .name = "Electric Guitar (Psychedelic)",
        .wave = W_ELECTRIC_GUITAR_1,
        .envelope = E_POLYNOMIAL_2,
        .easeInOut = 0,
        .min = 0.1,
        .max = 360
    },

    [I_ELECTRIC_GUITAR] = {
        .name = "Electric Guitar (Common)",
        .wave = W_ELECTRIC_GUITAR_3,
        .envelope = E_HIGH_MID_LOW_5,
        .easeInOut = 0,
        .min = 0.1,
        .max = 60
    },

    [I_OVERDRIVEN_GUITAR] = {
        .name = "Overdriven Guitar",
        .wave = W_ELECTRIC_GUITAR_2,
        .envelope = E_HIGH_MID_LOW_5,
        .easeInOut = 0,
        .min = 0.1,
        .max = 360,
    },

    [I_BASS_1] = {
        .name = "Acoustic Bass 1",
        .wave = W_BASS_1,
        .envelope = E_DROP_DECAY,
        .easeInOut = 0,
        .min = 0.12,
        .max = 40
    },

    [I_BASS_2] = {
        .name = "Acoustic Bass 2",
        .wave = W_BASS_2,
        .envelope = E_EXPONENTIAL_DECAY,
        .easeInOut = 0,
        .min = 0.12,
        .max = 40
    },

    [I_BASS_3] = {
        .name = "Slap Bass",
        .wave = W_BASS_3,
        .envelope = E_EXPONENTIAL_DECAY,
        .easeInOut = 0,
        .min = 0.12,
        .max = 20
    },

    [I_MELODICA] = {
        .name = "Melodica",
        .wave = W_MELODICA,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x12,
        .min = 0.22,
        .max = 60
    },

    [I_ACCORDION] = {
        .name = "Accordion",
        .wave = W_ACCORDION,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x22,
        .min = 0.23,
        .max = 60
    },

    [I_TRUMPET_1] = {
        .name = "Trumpet 1",
        .wave = W_TRUMPET_1,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x02,
        .min = 0.2,
        .max = 80
    },

    [I_TRUMPET_2] = {
        .name = "Trumpet 2",
        .wave = W_TRUMPET_2,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x02,
        .min = 0.15,
        .max = 200
    },

    [I_TROMBONE] = {
        .name = "Trombone",
        .wave = W_TROMBONE,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x12,
        .min = 0.2,
        .max = 120
    },

    [I_TROMBONE_HARD] = {
        .name = "Trombone Hard",
        .wave = W_TROMBONE_HARD,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x12,
        .min = 0.2,
        .max = 120
    },

    [I_BRASS] = {
        .name = "Brass",
        .wave = W_BRASS,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x12,
        .min = 0.2,
        .max = 120
    },

    [I_FRENCH_HORN] = {
        .name = "French Horn",
        .wave = W_FRENCH_HORN,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x12,
        .min = 0.22,
        .max = 120
    },

    [I_FLUTE_1] = {
        .name = "Flute 1",
        .wave = W_FLUTE_1,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x12,
        .min = 0.23,
        .max = 120
    },

    [I_FLUTE_2] = {
        .name = "Flute 2",
        .wave = W_FLUTE_2,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x12,
        .min = 0.23,
        .max = 120
    },

    [I_VOICE_1] = {
        .name = "Voice 1",
        .wave = W_VOICE_1,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x12,
        .min = 0.25,
        .max = 120
    },

    [I_VOICE_2] = {
        .name = "Voice 2",
        .wave = W_VOICE_2,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x12,
        .min = 0.25,
        .max = 120
    },

    [I_VOICE_3] = {
        .name = "Voice 3 (Aah)",
        .wave = W_VOICE_3,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x11,
        .min = 0.12,
        .max = 200
    },

    [I_VOICE_4] = {
        .name = "Voice 4 (Ooh)",
        .wave = W_VOICE_4,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x11,
        .min = 0.12,
        .max = 200
    },

    [I_SYNTH_1] = {
        .name = "Synth 1",
        .wave = W_SYNTH_1,
        .envelope = E_HIGH_MID_LOW_5,
        .easeInOut = 0,
        .min = 0.08,
        .max = 360
    },

    [I_PIZZICATO_STRINGS] = {
        .name = "Pizzicato Strings",
        .wave = W_VIOLIN_2,
        .envelope = E_EXPONENTIAL_DECAY,
        .easeInOut = 0,
        .min = 0.25,
        .max = 20
    },

    [I_CONTRABASS] = {
        .name = "Contrabass",
        .wave = W_CELLO_2,
        .envelope = E_HOLD_TRIGONOMETRIC,
        .easeInOut = 0x12,
        .min = 0.3,
        .max = 360
    },



    [I_TEST_INSTRUMENT] = {
        .name = "Test Instrument",
        .wave = W_PIANO_MID_3,
        .envelope = E_EXPONENTIAL_DECAY,
        .easeInOut = 0,
        .min = 0.12,
        .max = 30
    },

    [I_DRUMS] = {
        .name = "Drums",
        .wave = W_NO_WAVE,
        .envelope = E_HOLD_LINEAR,
        .easeInOut = 0,
        .min = 0.3,
        .max = 360
    }
};


const InstrumentFont drums[D_END] = {
    [D_KICK] = {
        .name = "Drum Kick",
        .wave = (Wave)D_KICK,
        .envelope = E_HOLD_LINEAR,
        .easeInOut = 0,
        .min = 0.1,
        .max = 0.6
    },

    [D_SNARE] = {
        .name = "Drum Snare",
        .wave = (Wave)D_SNARE,
        .envelope = E_HOLD_LINEAR,
        .easeInOut = 0,
        .min = 0.1,
        .max = 0.5
    },
    
    [D_HIHAT] = {
        .name = "Drum Hi-Hat",
        .wave = (Wave)D_HIHAT,
        .envelope = E_HOLD_LINEAR,
        .easeInOut = 0,
        .min = 0.08,
        .max = 0.5
    },

    [D_CYMBAL] = {
        .name = "Drum Cymbal",
        .wave = (Wave)D_CYMBAL,
        .envelope = E_HOLD_LINEAR,
        .easeInOut = 0,
        .min = 0.3,
        .max = 3.0
    },

    [D_TEST] = {
        .name = "Drum Test",
        .wave = (Wave)D_TEST,
        .envelope = E_HOLD_LINEAR,
        .easeInOut = 0,
        .min = 0.3,
        .max = 3.0
    }
};



double getEnvelopeValueForNote(Instrument inst, uint8_t note, double perc, double dt, double in, double out) {
    if (inst<I_DRUMS) {
        EnvelopeStruct env = {.perc=perc, .in=in, .out=out};
        if (instruments[inst].wave) return envelopeLUT[instruments[inst].envelope](env);
    } else if (inst==I_DRUMS) {
        if (note<D_END) return drumEnvelopeLUT[note](perc, dt);
    }
    return 0;
}


double getInstrumentWaveAndEnvelope(Instrument inst, double note, double perc, double dt, double in, double out, double inverseSampleRate, double* phase) {
    if (inst==I_DRUMS) {
        if (note>=D_END) return 0;
        return drumLUT[drums[(uint8_t)note].wave](perc, dt);
    } else {
        if (inst>=I_DRUMS) return 0;
        InstrumentFont instf = instruments[inst];
        EnvelopeStruct env = {.perc=perc, .in=in, .out=out};
        //printf("Instrument: %s\n", instf.name);
        return (envelopeLUT[instf.envelope](env))*(waveLUT[instf.wave](note, inverseSampleRate, phase));
    }
}