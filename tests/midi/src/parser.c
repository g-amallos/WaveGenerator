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

int parseHeader(FILE* fptr, MidiHeader* mh) {
    if (!fptr || !mh) return 1;

    const int mthd[4] = {'M', 'T', 'h', 'd'};
    for (int i=0; i<4; i++) if (fgetc(fptr)!=mthd[i]) return 1;
    if (parseUi32(fptr, &(mh->length))) return 2;
    if ((mh->length)<6) return 3;                   // Standard midi format needs at least 6 bytes, I think
    if (parseUi16(fptr, &(mh->format))) return 4;
    if ((mh->format)>=2) return 5;                  // Invalid format. Acceptable are 0 or 1, although 2 is legal, I won't support it
    if (parseUi16(fptr, &(mh->tracks))) return 6;
    if (parseUi16(fptr, &(mh->division))) return 7;
    //if ((mh->division)&0x80) return 8;                  // I won't support this
    for (uint32_t i=6; i<(mh->length); i++) {           // Move pointer forward by the bytes I don't handle lol
        if (fgetc(fptr)==EOF) return 9;
    }
    return 0;
}

void _logHeader(MidiHeader* header) {
    if (!header) return;
    printf("Parsed Header:\n- Length (4B):   %u\n- Format (2B):   %u\n- Tracks (2B):   %u\n- Division (2B): %u\n", header->length, header->format, header->tracks, header->division);
    if (header->length > 6) printf("- Ignored %u Bytes (unknown data)\n", header->length-6);
}


int parseMetaEvent(FILE* fptr, int* endTrack, uint32_t* bytes) {
    if (!fptr) return 1;
    int c=fgetc(fptr);
    if (c==EOF) return 1;
    c&=0xFF;
    int met = getMetaEventType(c);
    (*bytes)++;
    if (met<0 || met>=MET_END) {
        fprintf(stderr, "`parseMetaEvent()`: Error invalid meta event (code=%x)\n", c);
        return 1;
    }

    MetaEvent me = {.type=met, .length=0, .bytes=NULL};
    if (parseVLV(fptr, &(me.length), bytes)) return 1;

    printf("Meta Event: [%s]\n", metaEvents[met].event);

    if (me.length>0) {
        uint8_t* buf = malloc(me.length*sizeof(uint8_t));
        if (!buf) {
            fprintf(stderr, "`parseMetaEvent()`: Error malloc for buffer failed\n");
            return 1;
        }
        for (uint32_t i=0; i<me.length; i++) {
            if ((c=fgetc(fptr))==EOF) {     // Should handle memory leaks
                fprintf(stderr, "`parseMetaEvent()`: Error found EOF before buffer closed\n");
                return 1;
            }
            buf[i] = (uint8_t)(c);
        }
        me.bytes = buf;
        (*bytes)+=me.length;
        if (met==MET_COPYRIGHT_NOTICE || met==MET_TEXT_EVENT || met==MET_LYRIC_TEXT) {
            printf("ASCII: [");
            for (uint32_t i=0; i<me.length; i++) {
                putchar(buf[i]);
            }
        }
    }

    if (met==MET_END_OF_TRACK) *endTrack = 1;

    if (me.bytes) free(me.bytes);
    return 0;
}


int parseSysexEvent(FILE* fptr,  uint32_t* bytes) {
    int n=0, c;
    while (1) {
        n++;
        if ((c=fgetc(fptr))==EOF) {
            fprintf(stderr, "`parseSysexEvent()`: Error found EOF before closing 0xF7\n");
            return 1;
        }
        if (c==0xF7) break;
    }
    (*bytes)+=n;
    return 0;
}

int parseMidiEvent(FILE* fptr, uint32_t* bytes, uint8_t status) {
    uint8_t c = (status>>4);
    uint8_t channel = (status&0xF);

    uint8_t v1, v2;
    uint16_t pitchVal;

    switch (c) {

        case 0x8: {  // NOTE OFF
            if (parseUi8(fptr, &v1)) return 1;
            if (parseUi8(fptr, &v2)) return 1;
            if (v1&0x80 || v2&0x80) return 1;   // MSB should be 0
            printf("MIDI Event: [Note OFF]: channel=%u, key=%u, velocity=%u\n", channel, v1, v2);

            (*bytes)+=2;
            break;
        }

        case 0x9: {  // NOTE ON
            if (parseUi8(fptr, &v1)) return 1;
            if (parseUi8(fptr, &v2)) return 1;
            if (v1&0x80 || v2&0x80) return 1;   // MSB should be 0
            printf("MIDI Event: [Note ON]: channel=%u, key=%u, velocity=%u\n", channel, v1, v2);

            (*bytes)+=2;
            break;
        }

        case 0xA: {  // POLYPHONIC KEY PRESSURE
            if (parseUi8(fptr, &v1)) return 1;
            if (parseUi8(fptr, &v2)) return 1;
            if (v1&0x80 || v2&0x80) return 1;   // MSB should be 0
            printf("MIDI Event: [Polyphonic Key Pressure]: channel=%u, key=%u, velocity=%u\n", channel, v1, v2);

            (*bytes)+=2;
            break;
        }


        case 0xB: {  // CONTROL CHANGE
            if (parseUi8(fptr, &v1)) return 1;
            if (parseUi8(fptr, &v2)) return 1;
            if (v1&0x80 || v2&0x80) return 1;   // MSB should be 0
            printf("MIDI Event: [Control Change]: channel=%u, c=%x, v=%u\n", channel, v1, v2);

            (*bytes)+=2;
            break;
        }

        case 0xC: {  // PROGRAM CHANGE
            if (parseUi8(fptr, &v1)) return 1;
            if (v1&0x80) return 1;   // MSB should be 0
            printf("MIDI Event: [Program Change]: channel=%u, program=%u\n", channel, v1);

            (*bytes)++;
            break;
        }

        case 0xD: {  // CHANNEL PRESSURE
            if (parseUi8(fptr, &v1)) return 1;
            if (v1&0x80) return 1;   // MSB should be 0
            printf("MIDI Event: [Channel Pressure]: channel=%u, v=%u\n", channel, v1);

            (*bytes)++;
            break;
        }

        case 0xE: {  // PITCH WHEEL CHANGE
            if (parseUi8(fptr, &v1)) return 1;
            if (parseUi8(fptr, &v2)) return 1;
            if (v1&0x80 || v2&0x80) return 1;
            pitchVal = (v1&0x7F)|((v2&0x7F)<<7);
            printf("MIDI Event: [Pitch Wheel Change]: channel=%u, l=%x, m=%u --> v=%u\n", channel, v1, v2, pitchVal);

            (*bytes)+=2;
            break;
        }
        
        default:
            printf("Unknown event\n");
            return 1;
    }

    return 0;
}

int parseEvent(FILE* fptr, int* endTrack, uint32_t* bytes) {
    if (!fptr) return 1;

    uint32_t vtime;
    if (parseVLV(fptr, &vtime, bytes)) {
        fprintf(stderr, "`parseEvent()`: Error event vtime failed\n");
        return 1;
    }
    int c=fgetc(fptr);
    if (c==EOF) {
        fprintf(stderr, "`parseEvent()`: Error event MSB is EOF\n");
        return 1;
    }
    c&=0xFF;
    (*bytes)++;

    if (c==0xFF) return parseMetaEvent(fptr, endTrack, bytes);
    else if (c==0xF0 || c==0xF7) return parseSysexEvent(fptr, bytes);
    else if ((c>>4)>=0x8 && (c>>4)<0xF) return parseMidiEvent(fptr, bytes, c);
    else {
        fprintf(stderr, "`parseEvent()`: Error event MSB doesn't match anything (code=%x)\n", c);
        return 1;
    }

    return 0;
}


int parseEvents(FILE* fptr, TrackChunk* track, uint32_t* totalEvents) {
    if (!fptr || !track) return 1;
    uint32_t bytes=0;
    uint32_t target=track->length;
    uint32_t num=0;
    int endTrack=0, c;

    while (bytes<target) {
        num++;
        if (parseEvent(fptr, &endTrack, &bytes)) return 1;
    }
    
    for (uint32_t i=bytes; i<target; i++) {
        if ((c=fgetc(fptr))==EOF) {
            fprintf(stderr, "`parseEvents()`: Error found EOF in remaining bytes\n");
            return 1;
        }
    }

    (*totalEvents) = num;
    return 0;
}




int parseTrack(FILE* fptr, MidiHeader* mh, TrackChunk* track) {
    if (!fptr || !mh || !track) return 1;

    //long trackStart = ftell(fptr);
    const int mtrk[4] = {'M', 'T', 'r', 'k'};
    for (int i=0; i<4; i++) if (fgetc(fptr)!=mtrk[i]) {
        fprintf(stderr, "`parseTrack()`: Error parsing track's \"MTrk\"\n");
        return 1;
    }
    track->num = 0;
    if (parseUi32(fptr, &(track->length))) {
        fprintf(stderr, "`parseTrack()`: Error parsing track length\n");
        return 1;
    }

    printf("Parsing Track (Bytes: %u)\n", track->length);

    uint32_t totalEvents=0;
    if (parseEvents(fptr, track, &totalEvents)) return 1;
    
    printf("End of Track (events=%d)\n", totalEvents);
    track->num = totalEvents;

    return 0;
}

int parseMidiFile(FILE* fptr) {
    if (!fptr) {
        fprintf(stderr, "`FILE*` is NULL\n");
        return 1;
    }

    MidiHeader* mdHead = malloc(sizeof(MidiHeader));
    if (!mdHead) {
        fprintf(stderr, "malloc() for the MidiHeader failed\n");
        return 1;
    }

    int code;
    if ((code=parseHeader(fptr, mdHead))) {
        fprintf(stderr, "Header parsing failed (c:%u)\n", code);
        free(mdHead);
        return 1;
    }

    _logHeader(mdHead);

    TrackChunk* tracks = malloc((mdHead->tracks)*sizeof(TrackChunk));
    if (!tracks) {
        fprintf(stderr, "malloc() for the tracks failed\n");
        free(mdHead);
        return 1;
    }

    for (uint16_t track=0; track<(mdHead->tracks); track++) {
        if (parseTrack(fptr, mdHead, tracks+track)) {
            free(mdHead);
            free(tracks);
            fprintf(stderr, "Something unexpected happened, so parsing failed\n");
            return 1;
        }
    }

    printf("Parsed the whole MIDI file\n");
    return 0;
}