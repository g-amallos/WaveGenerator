#include "parser.h"
#include <stdlib.h>


int parseUi8(FILE* fptr, uint8_t* target) {
    int c;
    if ((c=fgetc(fptr))==EOF) return 1;
    *target = c;
    return 0;
}

int parseUi16(FILE* fptr, uint16_t* target) {
    int c;
    uint16_t r=0;
    for (int i=0; i<2; i++) {
        c=fgetc(fptr);
        if (c==EOF) return 1;
        r|=((c&0xFF)<<(1-i)*8);
    }
    *target = r;
    return 0;
}

int parseUi32(FILE* fptr, uint32_t* target) {
    int c;
    uint32_t r=0;
    for (int i=0; i<4; i++) {
        c=fgetc(fptr);
        if (c==EOF) return 1;
        r|=((c&0xFF)<<(3-i)*8);
    }
    *target = r;
    return 0;
}

int parseVLV(FILE* fptr, uint32_t* target, uint32_t* bytes) {
    int c, i=0;
    uint32_t r=0;
    while (1) {
        c=fgetc(fptr);
        if (c==EOF) {
            fprintf(stderr, "`parseVLV()`: Error found EOF before the last byte\n");
            return 1;
        }
        r = (r<<7)|(0x7F&c);
        (*bytes)++;
        if (!(c&0x80)) break;
        if ((++i)>4) {
            fprintf(stderr, "`parseVLV()`: Error didn't find the last byte at 4 bytes searched\n");
            return 1;
        }
    }
    *target = r;
    return 0;
}

int parseHeader(FILE* fptr, MidiData* mh) {
    if (!fptr || !mh) return 1;

    const int mthd[4] = {'M', 'T', 'h', 'd'};
    for (int i=0; i<4; i++) if (fgetc(fptr)!=mthd[i]) return 1;
    if (parseUi32(fptr, &(mh->length))) return 2;
    if ((mh->length)<6) return 3;                   // Standard midi format needs at least 6 bytes, I think
    if (parseUi16(fptr, &(mh->format))) return 4;
    if ((mh->format)>=2) return 5;                  // Invalid format. Acceptable are 0 or 1, although 2 is legal, I won't support it
    if (parseUi16(fptr, &(mh->tracks))) return 6;
    if (parseUi16(fptr, &(mh->division))) return 7;
    if ((mh->division)&0x8000) return 8;                // I won't support this
    for (uint32_t i=6; i<(mh->length); i++) {           // Move pointer forward by the bytes I don't handle lol
        if (fgetc(fptr)==EOF) return 9;
    }
    return 0;
}

void _logHeader(MidiData* header) {
    if (!header) return;
    printf("Parsed Header:\n- Length (4B):   %u\n- Format (2B):   %u\n- Tracks (2B):   %u\n- Division (2B): %u\n", header->length, header->format, header->tracks, header->division);
    if (header->length > 6) printf("- Ignored %u Bytes (unknown data)\n", header->length-6);
}


int parseMetaEvent(FILE* fptr, int* endTrack, uint32_t* bytes, TrackEvent* trackEv, LogsParams logsp) {
    if (!fptr) return 1+(trackEv->vtime)*0;
    int c=fgetc(fptr);
    if (c==EOF) return 1;
    c&=0xFF;
    int met = getMetaEventType(c);
    (*bytes)++;
    if (met<0 || met>=META_ET_END) {
        if (logsp.errors) fprintf(stderr, "`parseMetaEvent()`: Error invalid meta event (code=0x%x)\n", c);
        return 1;
    }

    MetaEvent me = {.type=met, .length=0, .bytes=NULL};
    if (parseVLV(fptr, &(me.length), bytes)) {
        if (logsp.errors) fprintf(stderr, "`parseMetaEvent()`: Error couldn't parse Variable Length Value - Meta Event Length\n");
        return 1;
    }

    if (me.type == META_ET_TEMPO_SETTING && me.length != 3) {
        if (logsp.errors) fprintf(stderr, "`parseMetaEvent()`: Error `TEMPO_SETTING` expects 3 bytes but got %u\n", me.length);
        return 1;
    }
    if (logsp.logs || logsp.debug) {
        const char* impl[] = {"Not implemented yet", "Implemented"};
        printf("Meta Event: [%s] (%s)", metaEvents[met].event, impl[metaEvents[met].implemented]);
    }

    
    if (trackEv) {
        trackEv->eventType = META_EVENT;
        trackEv->event.meta.type = met;     // `met` is of `enum MetaEventTypes` type
        trackEv->event.meta.length = me.length;
        trackEv->event.meta.bytes = NULL;
    }

    if (me.length>0) {
        me.bytes = malloc(me.length*sizeof(uint8_t));
        if (!(me.bytes)) {
            if (logsp.errors) fprintf(stderr, "`parseMetaEvent()`: Error malloc for buffer failed\n");
            return 1;
        }
        for (uint32_t i=0; i<me.length; i++) {
            if ((c=fgetc(fptr))==EOF) {     // Should handle memory leaks
                if (logsp.errors) fprintf(stderr, "`parseMetaEvent()`: Error found EOF before buffer closed\n");
                free(me.bytes);
                return 1;
            }
            (me.bytes)[i] = (uint8_t)(c);
        }
        (*bytes)+=me.length;
        if (logsp.logs) {
            if (met==META_ET_COPYRIGHT_NOTICE || met==META_ET_TEXT_EVENT || met==META_ET_LYRIC_TEXT || met==META_ET_SEQUENCE_OR_TRACK_NAME || met==META_ET_INSTRUMENT_NAME || met==META_ET_MARKER_TEXT) {
                printf(" ASCII: [");
                for (uint32_t i=0; i<me.length; i++) {
                    putchar((me.bytes)[i]);
                }
                putchar(']');
            }
        }
    }
    if (logsp.logs || logsp.debug) putchar('\n');

    if (met==META_ET_END_OF_TRACK) *endTrack = 1;

    if (me.bytes) {
        if (met==META_ET_TEMPO_SETTING && trackEv) trackEv->event.meta.bytes = me.bytes;
        else free(me.bytes);
    }
    return 0;
}


int parseSysexEvent(FILE* fptr,  uint32_t* bytes, TrackEvent* trackEv, LogsParams logsp) {
    /*
    int n=0, c;
    while (1) {
        n++;
        if ((c=fgetc(fptr))==EOF) {
            if (logsp.errors) fprintf(stderr, "`parseSysexEvent()`: Error found EOF before closing 0xF7\n");
            return 1;
        }
        if (c==0xF7) break;
    }
    (*bytes)+=n;*/

    uint32_t len=0;
    if (parseVLV(fptr, &len, bytes)) {
        if (logsp.errors) fprintf(stderr, "`parseSysexEvent()`: Error couldn't parse Variable Length Value - Sysex Event Length\n");
        return 1;
    }
    for (uint32_t i=0; i<len; i++) {
        if ((fgetc(fptr))==EOF) {
            if (logsp.errors) fprintf(stderr, "`parseSysexEvent()`: Error found EOF before closing the Sysex Event\n");
            return 1;
        }
    }
    (*bytes)+=len;
    if (trackEv && logsp.debug) printf("Found Sysex Event with data length of %u\n", len);
    
    if (trackEv) {
        trackEv->eventType = SYSEX_EVENT;
        trackEv->event.sysex.type = 1;  // Placeholder, cause I think it's kind of useless for my case
    }
    
    return 0;
}


int parseMidiEventClean(FILE* fptr, uint32_t* bytes, uint8_t status, TrackEvent* trackEv, LogsParams logsp) {
    uint8_t c = (status>>4);
    uint8_t channel = (status&0xF);

    int type = getMidiEventType(c);
    if (type<0 || type>=MIDI_ET_END) {
        if (logsp.errors) printf("Unknown event (status:0x%x)\n", c);
        return 1;
    }

    uint8_t v1=0, v2=0;
    if (midiEvents[type].expectedBytes>0) {
        if (parseUi8(fptr, &v1)) return 1;
        if (v1&0x80) return 1;

        if (midiEvents[type].expectedBytes>1) {
            if (parseUi8(fptr, &v2)) return 1;
            if (v2&0x80) return 1;
        }
    }

    if (logsp.logs || logsp.debug) {
        const char* impl[] = {"Not implemented yet", "Implemented"};
        printf("MIDI Event [%s] (%s): channel=%u, v1=%u", midiEvents[type].event, impl[midiEvents[type].implemented], channel, v1);
        if (midiEvents[type].expectedBytes>1) printf(", v2=%u", v2);
        putchar('\n');
    }

    if (trackEv) {
        trackEv->eventType = MIDI_EVENT;
        trackEv->event.midi.channel = channel;
        trackEv->event.midi.type = (type);  // `type` is of `enum MidiEventTypes` type
        trackEv->event.midi.val1 = v1;
        trackEv->event.midi.val2 = v2;
    }

    (*bytes)+=midiEvents[type].expectedBytes;
    return 0;
}


int parseMidiEvent(FILE* fptr, uint32_t* bytes, uint8_t status, TrackEvent* trackEv, LogsParams logsp) {    // Leaving this here, to remember how to use the values
    uint8_t c = (status>>4);
    uint8_t channel = (status&0xF);

    uint8_t v1, v2;
    uint16_t pitchVal;

    switch (c) {

        case 0x8: {  // NOTE OFF
            if (parseUi8(fptr, &v1)) return 1;
            if (parseUi8(fptr, &v2)) return 1;
            if (v1&0x80 || v2&0x80) return 1;   // MSB should be 0
            if (logsp.logs) printf("MIDI Event: [Note OFF]: channel=%u, key=%u, velocity=%u\n", channel, v1, v2);

            (*bytes)+=2;
            break;
        }

        case 0x9: {  // NOTE ON
            if (parseUi8(fptr, &v1)) return 1;
            if (parseUi8(fptr, &v2)) return 1;
            if (v1&0x80 || v2&0x80) return 1;   // MSB should be 0
            if (logsp.logs) printf("MIDI Event: [Note ON]: channel=%u, key=%u, velocity=%u\n", channel, v1, v2);

            (*bytes)+=2;
            break;
        }

        case 0xA: {  // POLYPHONIC KEY PRESSURE
            if (parseUi8(fptr, &v1)) return 1;
            if (parseUi8(fptr, &v2)) return 1;
            if (v1&0x80 || v2&0x80) return 1;   // MSB should be 0
            if (logsp.logs) printf("MIDI Event: [Polyphonic Key Pressure]: channel=%u, key=%u, velocity=%u\n", channel, v1, v2);

            (*bytes)+=2;
            break;
        }


        case 0xB: {  // CONTROL CHANGE              SHOULD IMPLEMENT control={1, 7, 11, 10, 74, 91, 93, 64, 72, 73}
            if (parseUi8(fptr, &v1)) return 1;
            if (parseUi8(fptr, &v2)) return 1;
            if (v1&0x80 || v2&0x80) return 1;   // MSB should be 0
            if (logsp.logs) printf("MIDI Event: [Control Change]: channel=%u, c=%x, v=%u\n", channel, v1, v2);

            (*bytes)+=2;
            break;
        }

        case 0xC: {  // PROGRAM CHANGE
            if (parseUi8(fptr, &v1)) return 1;
            if (v1&0x80) return 1;   // MSB should be 0
            if (logsp.logs) printf("MIDI Event: [Program Change]: channel=%u, program=%u\n", channel, v1);

            (*bytes)++;
            break;
        }

        case 0xD: {  // CHANNEL PRESSURE
            if (parseUi8(fptr, &v1)) return 1;
            if (v1&0x80) return 1;   // MSB should be 0
            if (logsp.logs) printf("MIDI Event: [Channel Pressure]: channel=%u, v=%u\n", channel, v1);

            (*bytes)++;
            break;
        }

        case 0xE: {  // PITCH WHEEL CHANGE
            if (parseUi8(fptr, &v1)) return 1;
            if (parseUi8(fptr, &v2)) return 1;
            if (v1&0x80 || v2&0x80) return 1;
            pitchVal = (v1&0x7F)|((v2&0x7F)<<7);
            if (logsp.logs) printf("MIDI Event: [Pitch Wheel Change]: channel=%u, l=%x, m=%u --> v=%u\n", channel, v1, v2, pitchVal);

            (*bytes)+=2;
            break;
        }
        
        default:
            if (logsp.errors) printf("Unknown event\n");
            return 1;
    }

    return 0*(trackEv->vtime);
}


int parseEvent(FILE* fptr, int* endTrack, uint32_t* bytes, int* prevStatus, TrackEvent* trackEv, LogsParams logsp) {
    if (!fptr) return 1;

    uint32_t vtime;
    if (parseVLV(fptr, &vtime, bytes)) {
        if (logsp.errors) fprintf(stderr, "`parseEvent()`: Error event vtime failed\n");
        return 1;
    }
    int c=fgetc(fptr);
    if (c==EOF) {
        if (logsp.errors) fprintf(stderr, "`parseEvent()`: Error event MSB is EOF\n");
        return 1;
    }
    c&=0xFF;
    (*bytes)++;

    if (trackEv) trackEv->vtime = vtime;
    if (logsp.debug && trackEv) printf("dtime=%u: ", vtime);

    if (c==0xFF) {
        (*prevStatus)=-1;
        return parseMetaEvent(fptr, endTrack, bytes, trackEv, logsp);
    } else if (c==0xF0 || c==0xF7) {
        (*prevStatus) = -1;
        return parseSysexEvent(fptr, bytes, trackEv, logsp);
    } else if ((c>>4)>=0x8 && (c>>4)<0xF) return parseMidiEventClean(fptr, bytes, ((*prevStatus)=c), trackEv, logsp);
    else if ((*prevStatus)>=0 && (((*prevStatus)>>4)>=0x8 && ((*prevStatus)>>4)<0xF)) {    // Running Status
        (*bytes)--;
        fseek(fptr, -1, SEEK_CUR);
        return parseMidiEventClean(fptr, bytes, *prevStatus, trackEv, logsp);
    } else {
        if (logsp.errors) fprintf(stderr, "`parseEvent()`: Error event MSB doesn't match anything (code=%x)\n", c);
        return 1;
    }

    return 0;
}


int parseEvents(FILE* fptr, TrackChunk* track, uint32_t* totalEvents, TrackEvent* trackEv, LogsParams logsp) {
    if (!fptr || !track) return 1;
    uint32_t bytes=0;
    uint32_t target=track->length;
    uint32_t num=0;
    int endTrack=0, c, prevStatus=-1;

    while (bytes<target) {
        if (parseEvent(fptr, &endTrack, &bytes, &prevStatus, (trackEv)?(trackEv+num):NULL, logsp)) return 1;
        num++;
    }

    if (bytes>target) {
        if (logsp.errors) fprintf(stderr, "`parseEvents()`: Error read %u bytes instead of %u (more is bad)\n", bytes, target);
        return 1;
    }
    
    for (uint32_t i=bytes; i<target; i++) {
        if ((c=fgetc(fptr))==EOF) {
            if (logsp.errors) fprintf(stderr, "`parseEvents()`: Error found EOF in remaining bytes\n");
            return 1;
        }
    }

    if (totalEvents) (*totalEvents) = num;
    return 0;
}




int parseTrack(FILE* fptr, MidiData* mh, TrackChunk* track, LogsParams logsp) {
    if (!fptr || !mh || !track) return 1;

    const int mtrk[4] = {'M', 'T', 'r', 'k'};
    for (int i=0; i<4; i++) if (fgetc(fptr)!=mtrk[i]) {
        if (logsp.errors) fprintf(stderr, "`parseTrack()`: Error parsing track's \"MTrk\"\n");
        return 1;
    }
    track->num = 0;
    track->events = NULL;
    if (parseUi32(fptr, &(track->length))) {
        if (logsp.errors) fprintf(stderr, "`parseTrack()`: Error parsing track length\n");
        return 1;
    }

    if (logsp.logs || logsp.debug) printf("Parsing Track (Bytes: %u)\n", track->length);

    uint32_t totalEvents=0;
    long trackStart = ftell(fptr);
    if (parseEvents(fptr, track, &totalEvents, NULL, (LogsParams){.debug=0, .errors=logsp.errors, .logs=0})) return 1;
    track->num = totalEvents;
    fseek(fptr, trackStart, SEEK_SET);

    TrackEvent* events = malloc(sizeof(TrackEvent)*totalEvents);
    if (!events) {
        if (logsp.errors) fprintf(stderr, "`parseTrack()`: Error malloc failed\n");
        return 1;
    }

    track->events = events;

    for (uint32_t i=0; i<totalEvents; i++) {
        events[i].eventType = 4;    // Something that makes no sense so that it's easy to spot a failed event parse
    }

    if (parseEvents(fptr, track, NULL, events, logsp)) return 1;
    if (logsp.logs || logsp.debug) printf("End of Track (events=%d)\n", totalEvents);

    return 0;
}

void freeParsedMidi(MidiData* md) {
    uint16_t n=0;

    if (!md) return;
    n = md->tracks;
    TrackChunk* tracks = md->trackChunks;
    if (tracks) {
        for (uint16_t i=0; i<n; i++) {
            if (tracks[i].num) {
                if (tracks[i].events) {
                    for (uint32_t j=0; j<tracks[i].num; j++) {
                        if (tracks[i].events[j].eventType==META_EVENT && tracks[i].events[j].event.meta.bytes) free(tracks[i].events[j].event.meta.bytes);
                        if (tracks[i].events[j].eventType>2) break;
                    }
                    free(tracks[i].events);
                } else break;
            }
        }
        free(tracks);
    }
    free(md);
}

MidiData* parseMidiFile(FILE* fptr, LogsParams logsp) {
    if (!fptr) {
        if (logsp.errors) fprintf(stderr, "`FILE*` is NULL\n");
        return NULL;
    }

    MidiData* md = malloc(sizeof(MidiData));
    if (!md) {
        if (logsp.errors) fprintf(stderr, "malloc() for the MidiHeader failed\n");
        return NULL;
    }

    int code;
    if ((code=parseHeader(fptr, md))) {
        if (logsp.errors) fprintf(stderr, "Header parsing failed (c:%u)\n", code);
        free(md);
        return NULL;
    }
    md->trackChunks = NULL;

    if (logsp.logs) _logHeader(md);

    (md->trackChunks) = malloc((md->tracks)*sizeof(TrackChunk));
    if (!(md->trackChunks)) {
        if (logsp.errors) fprintf(stderr, "malloc() for the tracks failed\n");
        free(md);
        return NULL;
    }

    for (uint16_t track=0; track<(md->tracks); track++) {
        (md->trackChunks)[track].events=NULL;
        (md->trackChunks)[track].num=0;
    }

    for (uint16_t track=0; track<(md->tracks); track++) {
        if (parseTrack(fptr, md, (md->trackChunks)+track, logsp)) {
            if (logsp.errors) fprintf(stderr, "Something unexpected happened, so parsing failed\n");
            freeParsedMidi(md);
            return NULL;
        }
    }

    if (logsp.logs) printf("Parsed the whole MIDI file\n");
    //freeParsedMidi(md);
    return md;
}