#include "instruments.h"
#include "envelopes.h"
#include "midiHandler.h"
#include "midiParser.h"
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



const MetaEvents metaEvents[META_ET_END] = {
    [META_ET_SEQUENCE_NUMBER] = {
        .type = 0x00,
        .event = "Sequence Number",
        .implemented = 0
    },

    [META_ET_TEXT_EVENT] = {
        .type = 0x01,
        .event = "Text Event",
        .implemented = 1
    },

    [META_ET_COPYRIGHT_NOTICE] = {
        .type = 0x02,
        .event = "Copyright Notice",
        .implemented = 1
    },

    [META_ET_SEQUENCE_OR_TRACK_NAME] = {
        .type = 0x03,
        .event = "Sequence Or Track Name",
        .implemented = 1
    },

    [META_ET_INSTRUMENT_NAME] = {
        .type = 0x04,
        .event = "Instrument Name",
        .implemented = 1
    },

    [META_ET_LYRIC_TEXT] = {
        .type = 0x05,
        .event = "Lyric Text",
        .implemented = 1
    },

    [META_ET_MARKER_TEXT] = {
        .type = 0x06,
        .event = "Marker Text",
        .implemented = 1
    },

    [META_ET_CUE_POINT] = {
        .type = 0x07,
        .event = "Cue Point",
        .implemented = 0
    },

    [META_ET_MIDI_CHANNEL_PREFIX_ASSIGNMENT] = {
        .type = 0x20,
        .event = "MIDI Channel Prefix Assignment",
        .implemented = 0
    },

    [META_ET_MIDI_PORT_PREFIX_ASSIGNMENT] = {
        .type = 0x21,
        .event = "MIDI Port Prefix Assignment",
        .implemented = 0
    },

    [META_ET_END_OF_TRACK] = {
        .type = 0x2F,
        .event = "End Of Track",
        .implemented = 1
    },

    [META_ET_TEMPO_SETTING] = {
        .type = 0x51,
        .event = "Tempo Setting",
        .implemented = 1
    },

    [META_ET_SMPTE_OFFSET] = {
        .type = 0x54,
        .event = "SMPTE Offset",
        .implemented = 0
    },

    [META_ET_TIME_SIGNATURE] = {
        .type = 0x58,
        .event = "Time Signature",
        .implemented = 0            // Would be fun to implement it
    },

    [META_ET_KEY_SIGNATURE] = {
        .type = 0x59,
        .event = "Key Signature",
        .implemented = 0            // Again, might be fun
    },

    [META_ET_SEQUENCER_SPECIFIC_EVENT] = {
        .type = 0x7F,
        .event = "Sequencer Specific Event",
        .implemented = 0
    }
};


const MidiEvents midiEvents[MIDI_ET_END] = {
    [MIDI_ET_NOTE_OFF] = {
        .status = 0x8,
        .expectedBytes = 2,
        .implemented = 1,
        .event = "Note Off"
    },

    [MIDI_ET_NOTE_ON] = {
        .status = 0x9,
        .expectedBytes = 2,
        .implemented = 1,
        .event = "Note On"
    },
    
    [MIDI_ET_POLYPHONIC_KEY_PRESSURE] = {
        .status = 0xA,
        .expectedBytes = 2,
        .implemented = 0,
        .event = "Polyphonic Key Pressure"
    },

    [MIDI_ET_CONTROL_CHANGE] = {
        .status = 0xB,
        .expectedBytes = 2,
        .implemented = 1,               // Kind of...
        .event = "Control Change"
    },
    
    [MIDI_ET_PROGRAM_CHANGE] = {
        .status = 0xC,
        .expectedBytes = 1,
        .implemented = 1,
        .event = "Program Change"
    },
    
    [MIDI_ET_CHANNEL_PRESSURE] = {
        .status = 0xD,
        .expectedBytes = 1,
        .implemented = 0,
        .event = "Channel Pressure"
    },
    
    [MIDI_ET_PITCH_WHEEL_CHANGE] = {
        .status = 0xE,
        .expectedBytes = 2,
        .implemented = 1,
        .event = "Pitch Wheel Change"
    }
    
};



MidiInstrumentConversion MidiInstrConv[128] = {
    [0] = {.midiName="Acoustic Grand Piano", .midiInstrument=0, .mwvInstrument=0, .volume=0},
    [1] = {.midiName="Bright Acoustic Piano", .midiInstrument=1, .mwvInstrument=0, .volume=0},
    [2] = {.midiName="Electric Grand Piano", .midiInstrument=2, .mwvInstrument=0, .volume=0},
    [3] = {.midiName="Honky-tonk Piano", .midiInstrument=3, .mwvInstrument=0, .volume=0},
    [4] = {.midiName="Electric Piano 1", .midiInstrument=4, .mwvInstrument=0, .volume=0},
    [5] = {.midiName="Electric Piano 2", .midiInstrument=5, .mwvInstrument=0, .volume=0},
    [6] = {.midiName="Harpsichord", .midiInstrument=6, .mwvInstrument=0, .volume=0},
    [7] = {.midiName="Clavinet", .midiInstrument=7, .mwvInstrument=0, .volume=0},
    [8] = {.midiName="Celesta", .midiInstrument=8, .mwvInstrument=0, .volume=0},
    [9] = {.midiName="Glockenspiel", .midiInstrument=9, .mwvInstrument=0, .volume=0},
    [10] = {.midiName="Music Box", .midiInstrument=10, .mwvInstrument=0, .volume=0},
    [11] = {.midiName="Vibraphone", .midiInstrument=11, .mwvInstrument=0, .volume=0},
    [12] = {.midiName="Marimba", .midiInstrument=12, .mwvInstrument=0, .volume=0},
    [13] = {.midiName="Xylophone", .midiInstrument=13, .mwvInstrument=0, .volume=0},
    [14] = {.midiName="Tubular Bells", .midiInstrument=14, .mwvInstrument=0, .volume=0},
    [15] = {.midiName="Dulcimer", .midiInstrument=15, .mwvInstrument=0, .volume=0},
    [16] = {.midiName="Drawbar Organ", .midiInstrument=16, .mwvInstrument=0, .volume=0},
    [17] = {.midiName="Percussive Organ", .midiInstrument=17, .mwvInstrument=0, .volume=0},
    [18] = {.midiName="Rock Organ", .midiInstrument=18, .mwvInstrument=0, .volume=0},
    [19] = {.midiName="Church Organ", .midiInstrument=19, .mwvInstrument=0, .volume=0},
    [20] = {.midiName="Reed Organ", .midiInstrument=20, .mwvInstrument=0, .volume=0},
    [21] = {.midiName="Accordion", .midiInstrument=21, .mwvInstrument=0, .volume=0},
    [22] = {.midiName="Harmonica", .midiInstrument=22, .mwvInstrument=0, .volume=0},
    [23] = {.midiName="Tango Accordion", .midiInstrument=23, .mwvInstrument=0, .volume=0},
    [24] = {.midiName="Acoustic Guitar (Nylon)", .midiInstrument=24, .mwvInstrument=0, .volume=0},
    [25] = {.midiName="Acoustic Guitar (Steel)", .midiInstrument=25, .mwvInstrument=0, .volume=0},
    [26] = {.midiName="Electric Guitar (Jazz)", .midiInstrument=26, .mwvInstrument=0, .volume=0},
    [27] = {.midiName="Electric Guitar (Clean)", .midiInstrument=27, .mwvInstrument=0, .volume=0},
    [28] = {.midiName="Electric Guitar (Muted)", .midiInstrument=28, .mwvInstrument=0, .volume=0},
    [29] = {.midiName="Overdriven Guitar", .midiInstrument=29, .mwvInstrument=0, .volume=0},
    [30] = {.midiName="Distortion Guitar", .midiInstrument=30, .mwvInstrument=0, .volume=0},
    [31] = {.midiName="Guitar Harmonics", .midiInstrument=31, .mwvInstrument=0, .volume=0},
    [32] = {.midiName="Acoustic Bass", .midiInstrument=32, .mwvInstrument=0, .volume=0},
    [33] = {.midiName="Electric Bass (Finger)", .midiInstrument=33, .mwvInstrument=0, .volume=0},
    [34] = {.midiName="Electric Bass (Pick)", .midiInstrument=34, .mwvInstrument=0, .volume=0},
    [35] = {.midiName="Fretless Bass", .midiInstrument=35, .mwvInstrument=0, .volume=0},
    [36] = {.midiName="Slap Bass 1", .midiInstrument=36, .mwvInstrument=0, .volume=0},
    [37] = {.midiName="Slap Bass 2", .midiInstrument=37, .mwvInstrument=0, .volume=0},
    [38] = {.midiName="Synth Bass 1", .midiInstrument=38, .mwvInstrument=0, .volume=0},
    [39] = {.midiName="Synth Bass 2", .midiInstrument=39, .mwvInstrument=0, .volume=0},
    [40] = {.midiName="Violin", .midiInstrument=40, .mwvInstrument=0, .volume=0},
    [41] = {.midiName="Viola", .midiInstrument=41, .mwvInstrument=0, .volume=0},
    [42] = {.midiName="Cello", .midiInstrument=42, .mwvInstrument=0, .volume=0},
    [43] = {.midiName="Contrabass", .midiInstrument=43, .mwvInstrument=0, .volume=0},
    [44] = {.midiName="Tremolo Strings", .midiInstrument=44, .mwvInstrument=0, .volume=0},
    [45] = {.midiName="Pizzicato Strings", .midiInstrument=45, .mwvInstrument=0, .volume=0},
    [46] = {.midiName="Orchestral Harp", .midiInstrument=46, .mwvInstrument=0, .volume=0},
    [47] = {.midiName="Timpani", .midiInstrument=47, .mwvInstrument=0, .volume=0},
    [48] = {.midiName="String Ensemble 1", .midiInstrument=48, .mwvInstrument=0, .volume=0},
    [49] = {.midiName="String Ensemble 2", .midiInstrument=49, .mwvInstrument=0, .volume=0},
    [50] = {.midiName="Synth Strings 1", .midiInstrument=50, .mwvInstrument=0, .volume=0},
    [51] = {.midiName="Synth Strings 2", .midiInstrument=51, .mwvInstrument=0, .volume=0},
    [52] = {.midiName="Choir Aahs", .midiInstrument=52, .mwvInstrument=0, .volume=0},
    [53] = {.midiName="Voice Oohs", .midiInstrument=53, .mwvInstrument=0, .volume=0},
    [54] = {.midiName="Synth Voice", .midiInstrument=54, .mwvInstrument=0, .volume=0},
    [55] = {.midiName="Orchestra Hit", .midiInstrument=55, .mwvInstrument=0, .volume=0},
    [56] = {.midiName="Trumpet", .midiInstrument=56, .mwvInstrument=0, .volume=0},
    [57] = {.midiName="Trombone", .midiInstrument=57, .mwvInstrument=0, .volume=0},
    [58] = {.midiName="Tuba", .midiInstrument=58, .mwvInstrument=0, .volume=0},
    [59] = {.midiName="Muted Trumpet", .midiInstrument=59, .mwvInstrument=0, .volume=0},
    [60] = {.midiName="French Horn", .midiInstrument=60, .mwvInstrument=0, .volume=0},
    [61] = {.midiName="Brass Section", .midiInstrument=61, .mwvInstrument=0, .volume=0},
    [62] = {.midiName="Synth Brass 1", .midiInstrument=62, .mwvInstrument=0, .volume=0},
    [63] = {.midiName="Synth Brass 2", .midiInstrument=63, .mwvInstrument=0, .volume=0},
    [64] = {.midiName="Soprano Sax", .midiInstrument=64, .mwvInstrument=0, .volume=0},
    [65] = {.midiName="Alto Sax", .midiInstrument=65, .mwvInstrument=0, .volume=0},
    [66] = {.midiName="Tenor Sax", .midiInstrument=66, .mwvInstrument=0, .volume=0},
    [67] = {.midiName="Baritone Sax", .midiInstrument=67, .mwvInstrument=0, .volume=0},
    [68] = {.midiName="Oboe", .midiInstrument=68, .mwvInstrument=0, .volume=0},
    [69] = {.midiName="English Horn", .midiInstrument=69, .mwvInstrument=0, .volume=0},
    [70] = {.midiName="Bassoon", .midiInstrument=70, .mwvInstrument=0, .volume=0},
    [71] = {.midiName="Clarinet", .midiInstrument=71, .mwvInstrument=0, .volume=0},
    [72] = {.midiName="Piccolo", .midiInstrument=72, .mwvInstrument=0, .volume=0},
    [73] = {.midiName="Flute", .midiInstrument=73, .mwvInstrument=0, .volume=0},
    [74] = {.midiName="Recorder", .midiInstrument=74, .mwvInstrument=0, .volume=0},
    [75] = {.midiName="Pan Flute", .midiInstrument=75, .mwvInstrument=0, .volume=0},
    [76] = {.midiName="Blown Bottle", .midiInstrument=76, .mwvInstrument=0, .volume=0},
    [77] = {.midiName="Shakuhachi", .midiInstrument=77, .mwvInstrument=0, .volume=0},
    [78] = {.midiName="Whistle", .midiInstrument=78, .mwvInstrument=0, .volume=0},
    [79] = {.midiName="Ocarina", .midiInstrument=79, .mwvInstrument=0, .volume=0},
    [80] = {.midiName="Lead 1 (Square)", .midiInstrument=80, .mwvInstrument=0, .volume=0},
    [81] = {.midiName="Lead 2 (Sawtooth)", .midiInstrument=81, .mwvInstrument=0, .volume=0},
    [82] = {.midiName="Lead 3 (Calliope)", .midiInstrument=82, .mwvInstrument=0, .volume=0},
    [83] = {.midiName="Lead 4 (Chiff)", .midiInstrument=83, .mwvInstrument=0, .volume=0},
    [84] = {.midiName="Lead 5 (Charang)", .midiInstrument=84, .mwvInstrument=0, .volume=0},
    [85] = {.midiName="Lead 6 (Voice)", .midiInstrument=85, .mwvInstrument=0, .volume=0},
    [86] = {.midiName="Lead 7 (Fifths)", .midiInstrument=86, .mwvInstrument=0, .volume=0},
    [87] = {.midiName="Lead 8 (Bass + Lead)", .midiInstrument=87, .mwvInstrument=0, .volume=0},
    [88] = {.midiName="Pad 1 (New Age)", .midiInstrument=88, .mwvInstrument=0, .volume=0},
    [89] = {.midiName="Pad 2 (Warm)", .midiInstrument=89, .mwvInstrument=0, .volume=0},
    [90] = {.midiName="Pad 3 (Polysynth)", .midiInstrument=90, .mwvInstrument=0, .volume=0},
    [91] = {.midiName="Pad 4 (Choir)", .midiInstrument=91, .mwvInstrument=0, .volume=0},
    [92] = {.midiName="Pad 5 (Bowed)", .midiInstrument=92, .mwvInstrument=0, .volume=0},
    [93] = {.midiName="Pad 6 (Metallic)", .midiInstrument=93, .mwvInstrument=0, .volume=0},
    [94] = {.midiName="Pad 7 (Halo)", .midiInstrument=94, .mwvInstrument=0, .volume=0},
    [95] = {.midiName="Pad 8 (Sweep)", .midiInstrument=95, .mwvInstrument=0, .volume=0},
    [96] = {.midiName="FX 1 (Rain)", .midiInstrument=96, .mwvInstrument=0, .volume=0},
    [97] = {.midiName="FX 2 (Soundtrack)", .midiInstrument=97, .mwvInstrument=0, .volume=0},
    [98] = {.midiName="FX 3 (Crystal)", .midiInstrument=98, .mwvInstrument=0, .volume=0},
    [99] = {.midiName="FX 4 (Atmosphere)", .midiInstrument=99, .mwvInstrument=0, .volume=0},
    [100] = {.midiName="FX 5 (Brightness)", .midiInstrument=100, .mwvInstrument=0, .volume=0},
    [101] = {.midiName="FX 6 (Goblins)", .midiInstrument=101, .mwvInstrument=0, .volume=0},
    [102] = {.midiName="FX 7 (Echoes)", .midiInstrument=102, .mwvInstrument=0, .volume=0},
    [103] = {.midiName="FX 8 (Sci-Fi)", .midiInstrument=103, .mwvInstrument=0, .volume=0},
    [104] = {.midiName="Sitar", .midiInstrument=104, .mwvInstrument=0, .volume=0},
    [105] = {.midiName="Banjo", .midiInstrument=105, .mwvInstrument=0, .volume=0},
    [106] = {.midiName="Shamisen", .midiInstrument=106, .mwvInstrument=0, .volume=0},
    [107] = {.midiName="Koto", .midiInstrument=107, .mwvInstrument=0, .volume=0},
    [108] = {.midiName="Kalimba", .midiInstrument=108, .mwvInstrument=0, .volume=0},
    [109] = {.midiName="Bag Pipe", .midiInstrument=109, .mwvInstrument=0, .volume=0},
    [110] = {.midiName="Fiddle", .midiInstrument=110, .mwvInstrument=0, .volume=0},
    [111] = {.midiName="Shanai", .midiInstrument=111, .mwvInstrument=0, .volume=0},
    [112] = {.midiName="Tinkle Bell", .midiInstrument=112, .mwvInstrument=0, .volume=0},
    [113] = {.midiName="Agogo", .midiInstrument=113, .mwvInstrument=0, .volume=0},
    [114] = {.midiName="Steel Drums", .midiInstrument=114, .mwvInstrument=0, .volume=0},
    [115] = {.midiName="Woodblock", .midiInstrument=115, .mwvInstrument=0, .volume=0},
    [116] = {.midiName="Taiko Drum", .midiInstrument=116, .mwvInstrument=0, .volume=0},
    [117] = {.midiName="Melodic Tom", .midiInstrument=117, .mwvInstrument=0, .volume=0},
    [118] = {.midiName="Synth Drum", .midiInstrument=118, .mwvInstrument=0, .volume=0},
    [119] = {.midiName="Reverse Cymbal", .midiInstrument=119, .mwvInstrument=0, .volume=0},
    [120] = {.midiName="Guitar Fret Noise", .midiInstrument=120, .mwvInstrument=0, .volume=0},
    [121] = {.midiName="Breath Noise", .midiInstrument=121, .mwvInstrument=0, .volume=0},
    [122] = {.midiName="Seashore", .midiInstrument=122, .mwvInstrument=0, .volume=0},
    [123] = {.midiName="Bird Tweet", .midiInstrument=123, .mwvInstrument=0, .volume=0},
    [124] = {.midiName="Telephone Ring", .midiInstrument=124, .mwvInstrument=0, .volume=0},
    [125] = {.midiName="Helicopter", .midiInstrument=125, .mwvInstrument=0, .volume=0},
    [126] = {.midiName="Applause", .midiInstrument=126, .mwvInstrument=0, .volume=0},
    [127] = {.midiName="Gunshot", .midiInstrument=127, .mwvInstrument=0, .volume=0},
};

MidiDrumConversion MidiDrumConv[47] = {
    [0] = {.midiName="Acoustic Bass Drum", .midiDrum=35, .mwvDrum=0, .volume=0},
    [1] = {.midiName="Bass Drum 1", .midiDrum=36, .mwvDrum=0, .volume=0},
    [2] = {.midiName="Side Stick", .midiDrum=37, .mwvDrum=0, .volume=0},
    [3] = {.midiName="Acoustic Snare", .midiDrum=38, .mwvDrum=0, .volume=0},
    [4] = {.midiName="Hand Clap", .midiDrum=39, .mwvDrum=0, .volume=0},
    [5] = {.midiName="Electric Snare", .midiDrum=40, .mwvDrum=0, .volume=0},
    [6] = {.midiName="Low Floor Tom", .midiDrum=41, .mwvDrum=0, .volume=0},
    [7] = {.midiName="Closed Hi Hat", .midiDrum=42, .mwvDrum=0, .volume=0},
    [8] = {.midiName="High Floor Tom", .midiDrum=43, .mwvDrum=0, .volume=0},
    [9] = {.midiName="Pedal Hi-Hat", .midiDrum=44, .mwvDrum=0, .volume=0},
    [10] = {.midiName="Low Tom", .midiDrum=45, .mwvDrum=0, .volume=0},
    [11] = {.midiName="Open Hi-Hat", .midiDrum=46, .mwvDrum=0, .volume=0},
    [12] = {.midiName="Low-Mid Tom", .midiDrum=47, .mwvDrum=0, .volume=0},
    [13] = {.midiName="Hi Mid Tom", .midiDrum=48, .mwvDrum=0, .volume=0},
    [14] = {.midiName="Crash Cymbal 1", .midiDrum=49, .mwvDrum=0, .volume=0},
    [15] = {.midiName="High Tom", .midiDrum=50, .mwvDrum=0, .volume=0},
    [16] = {.midiName="Ride Cymbal 1", .midiDrum=51, .mwvDrum=0, .volume=0},
    [17] = {.midiName="Chinese Cymbal", .midiDrum=52, .mwvDrum=0, .volume=0},
    [18] = {.midiName="Ride Bell", .midiDrum=53, .mwvDrum=0, .volume=0},
    [19] = {.midiName="Tambourine", .midiDrum=54, .mwvDrum=0, .volume=0},
    [20] = {.midiName="Splash Cymbal", .midiDrum=55, .mwvDrum=0, .volume=0},
    [21] = {.midiName="Cowbell", .midiDrum=56, .mwvDrum=0, .volume=0},
    [22] = {.midiName="Crash Cymbal 2", .midiDrum=57, .mwvDrum=0, .volume=0},
    [23] = {.midiName="Vibraslap", .midiDrum=58, .mwvDrum=0, .volume=0},
    [24] = {.midiName="Ride Cymbal 2", .midiDrum=59, .mwvDrum=0, .volume=0},
    [25] = {.midiName="Hi Bongo", .midiDrum=60, .mwvDrum=0, .volume=0},
    [26] = {.midiName="Low Bongo", .midiDrum=61, .mwvDrum=0, .volume=0},
    [27] = {.midiName="Mute Hi Conga", .midiDrum=62, .mwvDrum=0, .volume=0},
    [28] = {.midiName="Open Hi Conga", .midiDrum=63, .mwvDrum=0, .volume=0},
    [29] = {.midiName="Low Conga", .midiDrum=64, .mwvDrum=0, .volume=0},
    [30] = {.midiName="High Timbale", .midiDrum=65, .mwvDrum=0, .volume=0},
    [31] = {.midiName="Low Timbale", .midiDrum=66, .mwvDrum=0, .volume=0},
    [32] = {.midiName="High Agogo", .midiDrum=67, .mwvDrum=0, .volume=0},
    [33] = {.midiName="Low Agogo", .midiDrum=68, .mwvDrum=0, .volume=0},
    [34] = {.midiName="Cabasa", .midiDrum=69, .mwvDrum=0, .volume=0},
    [35] = {.midiName="Maracas", .midiDrum=70, .mwvDrum=0, .volume=0},
    [36] = {.midiName="Short Whistle", .midiDrum=71, .mwvDrum=0, .volume=0},
    [37] = {.midiName="Long Whistle", .midiDrum=72, .mwvDrum=0, .volume=0},
    [38] = {.midiName="Short Guiro", .midiDrum=73, .mwvDrum=0, .volume=0},
    [39] = {.midiName="Long Guiro", .midiDrum=74, .mwvDrum=0, .volume=0},
    [40] = {.midiName="Claves", .midiDrum=75, .mwvDrum=0, .volume=0},
    [41] = {.midiName="Hi Wood Block", .midiDrum=76, .mwvDrum=0, .volume=0},
    [42] = {.midiName="Low Wood Block", .midiDrum=77, .mwvDrum=0, .volume=0},
    [43] = {.midiName="Mute Cuica", .midiDrum=78, .mwvDrum=0, .volume=0},
    [44] = {.midiName="Open Cuica", .midiDrum=79, .mwvDrum=0, .volume=0},
    [45] = {.midiName="Mute Triangle", .midiDrum=80, .mwvDrum=0, .volume=0},
    [46] = {.midiName="Open Triangle", .midiDrum=81, .mwvDrum=0, .volume=0},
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
        return (envelopeLUT[instf.envelope](env))*(waveLUT[instf.wave](note, inverseSampleRate, phase));
    }
}


int getMetaEventType(uint8_t type) {
    for (int i=0; i<META_ET_END; i++) {
        if (metaEvents[i].type == type) return i;
    }
    return -1;
}

int getMidiEventType(uint8_t status) {
    for (int i=0; i<MIDI_ET_END; i++) {
        if (midiEvents[i].status == status) return i;
    }
    return -1;
}

enum MidiMessagesConversion convertEventToMessage(TrackEvent ev) {
    if (ev.eventType == META_EVENT) {
        if (ev.event.meta.type == META_ET_TEMPO_SETTING) return MEC_TEMPO_SETTING;
        else return MEC_IGNORE;
    } else if (ev.eventType == MIDI_EVENT) {
        if (ev.event.meta.type == MIDI_ET_NOTE_OFF) return MEC_NOTE_OFF;
        else if (ev.event.meta.type == MIDI_ET_NOTE_ON) return MEC_NOTE_ON;
        else if (ev.event.meta.type == MIDI_ET_CONTROL_CHANGE) return MEC_CONTROL_CHANGE;
        else if (ev.event.meta.type == MIDI_ET_PROGRAM_CHANGE) return MEC_PROGRAM_CHANGE;
        else if (ev.event.meta.type == MIDI_ET_PITCH_WHEEL_CHANGE) return MEC_PITCH_WHEEL_CHANGE;
        else return MEC_IGNORE;
    } else return MEC_IGNORE;
}