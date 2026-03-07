#include "parser.h"
#include "handler.h"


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
        .implemented = 0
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
        .implemented = 0            // MUST IMPLEMENT IT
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
        .implemented = 0,
        .event = "Note Off"
    },

    [MIDI_ET_NOTE_ON] = {
        .status = 0x9,
        .expectedBytes = 2,
        .implemented = 0,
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
        .implemented = 0,
        .event = "Control Change"
    },
    
    [MIDI_ET_PROGRAM_CHANGE] = {
        .status = 0xC,
        .expectedBytes = 1,
        .implemented = 0,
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
        .implemented = 0,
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