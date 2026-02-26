#ifndef H_PARSER
#define H_PARSER

#include <stdint.h>
#include <stdio.h>


typedef struct {
    uint32_t length;
    uint16_t format;
    uint16_t tracks;
    uint16_t division;
} MidiHeader;

enum EventTypes {
    MIDI_EVENT,
    META_EVENT,
    SYSEX_EVENT
};

enum MetaEventTypes {
    MET_SEQUENCE_NUMBER,
    MET_TEXT_EVENT,
    MET_COPYRIGHT_NOTICE,
    MET_SEQUENCE_OR_TRACK_NAME,
    MET_INSTRUMENT_NAME,
    MET_LYRIC_TEXT,
    MET_MARKER_TEXT,
    MET_CUE_POINT,
    MET_MIDI_CHANNEL_PREFIX_ASSIGNMENT,
    MET_END_OF_TRACK,
    MET_TEMPO_SETTING,
    MET_SMPTE_OFFSET,
    MET_TIME_SIGNATURE,
    MET_KEY_SIGNATURE,
    MET_SEQUENCER_SPECIFIC_EVENT,

    MET_END
};

typedef struct {
    uint8_t type;
    const char* event; 
} MetaEvents;

extern const MetaEvents metaEvents[MET_END];
int getMetaEventType(uint8_t type);


typedef struct {
    enum MetaEventTypes type;
    uint32_t length;
    uint8_t* bytes;
} MetaEvent;



typedef struct {
    uint8_t type;
} MidiEvent;


typedef struct {
    uint8_t type;
} SysexEvent;



typedef struct {
    uint32_t vtime;
    enum EventTypes eventType;
    union {
        MetaEvent* meta;
        MidiEvent* midi;
        SysexEvent* sysex;
    } event;
} TrackEvent;





typedef struct {
    uint32_t length;
    uint32_t num;
    TrackEvent* events;
} TrackChunk;


int parseMidiFile(FILE* fptr);


#endif