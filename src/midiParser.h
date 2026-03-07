#ifndef H_PARSER
#define H_PARSER

#include <stdint.h>
#include <stdio.h>


typedef struct {
    uint8_t debug;
    uint8_t logs;
    uint8_t errors;
} LogsParams;


enum EventTypes {
    META_EVENT,
    MIDI_EVENT,
    SYSEX_EVENT
};

enum MetaEventTypes {
    META_ET_SEQUENCE_NUMBER,
    META_ET_TEXT_EVENT,
    META_ET_COPYRIGHT_NOTICE,
    META_ET_SEQUENCE_OR_TRACK_NAME,
    META_ET_INSTRUMENT_NAME,
    META_ET_LYRIC_TEXT,
    META_ET_MARKER_TEXT,
    META_ET_CUE_POINT,
    META_ET_MIDI_CHANNEL_PREFIX_ASSIGNMENT,
    META_ET_MIDI_PORT_PREFIX_ASSIGNMENT,
    META_ET_END_OF_TRACK,
    META_ET_TEMPO_SETTING,
    META_ET_SMPTE_OFFSET,
    META_ET_TIME_SIGNATURE,
    META_ET_KEY_SIGNATURE,
    META_ET_SEQUENCER_SPECIFIC_EVENT,
    

    META_ET_END
};

enum MidiEventTypes {
    MIDI_ET_NOTE_OFF,
    MIDI_ET_NOTE_ON,
    MIDI_ET_POLYPHONIC_KEY_PRESSURE,
    MIDI_ET_CONTROL_CHANGE,
    MIDI_ET_PROGRAM_CHANGE,
    MIDI_ET_CHANNEL_PRESSURE,
    MIDI_ET_PITCH_WHEEL_CHANGE,

    MIDI_ET_END
};

typedef struct {
    uint8_t type;
    uint8_t implemented;
    const char* event;
} MetaEvents;

typedef struct {
    uint8_t status;
    uint8_t expectedBytes;
    uint8_t implemented;
    const char* event;
} MidiEvents;

extern const MetaEvents metaEvents[META_ET_END];
extern const MidiEvents midiEvents[MIDI_ET_END];
int getMetaEventType(uint8_t type);
int getMidiEventType(uint8_t status);


typedef struct {
    uint8_t type;  // enum MetaEventTypes
    uint32_t length;
    uint8_t* bytes;
} MetaEvent;



typedef struct {
    uint8_t type;   // enum MidiEventTypes
    uint8_t channel;
    uint8_t val1;
    uint8_t val2;
} MidiEvent;


typedef struct {
    uint8_t type;
} SysexEvent;



typedef struct {
    uint32_t vtime;
    enum EventTypes eventType;
    union {
        MetaEvent meta;
        MidiEvent midi;
        SysexEvent sysex;
    } event;
} TrackEvent;



typedef struct {
    uint32_t length;
    uint32_t num;
    TrackEvent* events;
} TrackChunk;


typedef struct {
    uint32_t length;
    uint16_t format;
    uint16_t tracks;
    uint16_t division;
    TrackChunk* trackChunks;
} MidiData;


MidiData* parseMidiFile(FILE* fptr, LogsParams logsp);
void freeParsedMidi(MidiData* md);

#endif