#include "parser.h"


const MetaEvents metaEvents[15] = {
    [MET_SEQUENCE_NUMBER] = {
        .type = 0x00,
        .event = "Sequence number"
    },

    [MET_TEXT_EVENT] = {
        .type = 0x01,
        .event = "Text event"
    },

    [MET_COPYRIGHT_NOTICE] = {
        .type = 0x02,
        .event = "Copyright notice"
    },

    [MET_SEQUENCE_OR_TRACK_NAME] = {
        .type = 0x03,
        .event = "Sequence or track name"
    },

    [MET_INSTRUMENT_NAME] = {
        .type = 0x04,
        .event = "Instrument name"
    },

    [MET_LYRIC_TEXT] = {
        .type = 0x05,
        .event = "Lyric text"
    },

    [MET_MARKER_TEXT] = {
        .type = 0x06,
        .event = "Marker text"
    },

    [MET_CUE_POINT] = {
        .type = 0x07,
        .event = "Cue point"
    },

    [MET_MIDI_CHANNEL_PREFIX_ASSIGNMENT] = {
        .type = 0x20,
        .event = "MIDI channel prefix assignment"
    },

    [MET_END_OF_TRACK] = {
        .type = 0x2F,
        .event = "End of track"
    },

    [MET_TEMPO_SETTING] = {
        .type = 0x51,
        .event = "Tempo setting"
    },

    [MET_SMPTE_OFFSET] = {
        .type = 0x54,
        .event = "SMPTE offset"
    },

    [MET_TIME_SIGNATURE] = {
        .type = 0x58,
        .event = "Time signature"
    },

    [MET_KEY_SIGNATURE] = {
        .type = 0x59,
        .event = "Key signature"
    },

    [MET_SEQUENCER_SPECIFIC_EVENT] = {
        .type = 0x7F,
        .event = "Sequencer specific event"
    }
};


int getMetaEventType(uint8_t type) {
    for (int i=0; i<MET_END; i++) {
        if (metaEvents[i].type == type) return i;
    }
    return -1;
}