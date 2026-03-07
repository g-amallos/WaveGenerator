#ifndef H_HANDLER
#define H_HANDLER

#include "parser.h"
#include <stdint.h>


enum MidiMessagesConversion {
    MEC_NOTE_OFF,
    MEC_NOTE_ON,
    MEC_CONTROL_CHANGE,
    MEC_PROGRAM_CHANGE,
    MEC_PITCH_WHEEL_CHANGE,

    MEC_TEMPO_SETTING,

    MEC_EVALUATED_PITCH,

    MEC_IGNORE,
    MEC_END
};


typedef struct {
    double time;
    enum MidiMessagesConversion message;
    int16_t channel;
    uint8_t val1;
    uint8_t val2;
    uint8_t val3;
} MidiMessage;


typedef struct {
    uint8_t program;
    uint8_t volume;             // Default: 127
    uint8_t bendBandwidthX;
    uint8_t bendBandwidthY;     
    float bendBandwidth;        // 2 semitones
    float pitchVal;             // Default: 0 (actual semitones above or below)
    uint16_t pitchBend;         // Default: 8192
    uint16_t evalBend;          // Evaluated value, default: 32768
    uint8_t rpn_lsb;
    uint8_t rpn_msb;

    uint8_t pan;                // Not implemented (yet?)

} ChannelState;


typedef struct {
    uint32_t idx;
    uint32_t ticksLeft;
    TrackEvent* origin;
    uint32_t total;
    uint8_t alive;              // If it hasn't ended it's 1, otherwise it's 0
} TrackState;

typedef struct {
    uint32_t division;
    uint32_t microsecondsPQN;   // Default: 500000
    double tempo;               // Default: 120 BPM
    double timestamp;
    ChannelState channels[16];
} MidiController;


typedef struct {
    uint8_t midiInstrument;
    uint8_t mwvInstrument;
    double volume;
    const char* midiName;
} MidiInstrumentConversion;

typedef struct {
    uint8_t midiDrum;
    uint8_t mwvDrum;
    double volume;
    const char* midiName;
} MidiDrumConversion;


typedef struct {
    uint16_t bend;
    uint16_t timestamp;
} bendStruct;

typedef struct {
    uint8_t note;
    uint8_t mode;
    uint8_t volume;
    uint8_t envelope;
    uint8_t speakerOutput;
    uint8_t easeInOut;
    uint16_t duration;
    uint32_t timestamp;
    double phase;
    uint16_t totalBends;
    bendStruct* bends;
} noteObject;

typedef struct {
    uint32_t bitsPerSample;
    uint32_t tempo;
    uint32_t notes;
    uint32_t stereo;
    noteObject* array;
} mwvObject;

typedef struct {
    uint8_t note;
    uint8_t mode;
    uint8_t volume;
} NoteConversion;

typedef struct {
    uint8_t instrument;
    uint8_t mwv;
    uint16_t notes;
} InstrumentStats;

enum MidiMessagesConversion convertEventToMessage(TrackEvent ev);

int convertToMWV(MidiData* md, const char* filename, uint32_t quality, double rate, LogsParams logsp);
NoteConversion convertNote(uint8_t channel, uint8_t program, uint8_t note, uint8_t volume);
int updateInstrumentStats(InstrumentStats* stats, uint8_t channel, uint8_t program);
int printInstrumentStats(InstrumentStats* stats);

extern MidiInstrumentConversion MidiInstrConv[128];
extern MidiDrumConversion MidiDrumConv[47]; // Offset by 35

#endif