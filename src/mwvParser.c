#include "mwvParser.h"
#include <stdlib.h>
#include "instruments.h"


typedef struct {
    uint32_t timestamp;
    uint8_t mode;
    uint8_t volume;
} volumeAE;


void freeMWVObject(mwvObject* mwvObj) {
    if (!mwvObj) return;
    for (uint32_t i=0; i<mwvObj->notes; i++) {
        if ((mwvObj->array)[i].totalBends>0 && (mwvObj->array)[i].bends) free((mwvObj->array)[i].bends);
    }
    if (mwvObj->array) free(mwvObj->array);
    free(mwvObj);
}

uint32_t _parseUI32(FILE* fptr, int* eofFound) {
    if (!fptr) return 0;
    uint32_t p=0;
    int c=0;
    for (int i=0; i<4; i++) {
        c=fgetc(fptr);
        if (c==EOF) {
            *eofFound = 1;
            return 0;
        }
        p|=(c<<(8*i));
    }
    return p;
}

uint16_t _parseUI16(FILE* fptr, int* eofFound) {
    if (!fptr) return 0;
    uint16_t p=0;
    int c=0;
    for (int i=0; i<2; i++) {
        c=fgetc(fptr);
        if (c==EOF) {
            *eofFound = 1;
            return 0;
        }
        p|=(c<<(8*i));
    }
    return p;
}

uint8_t _parseUI8(FILE* fptr, int* eofFound) {
    if (!fptr) return 0;
    uint8_t p=0;
    int c=0;
    c=fgetc(fptr);
    if (c==EOF) {
        *eofFound = 1;
        return 0;
    }
    p = (uint8_t)c;
    return p;
}


bendStruct* parseNbendStructs(FILE* fptr, int* eofFound, uint16_t n) {
    if (!fptr || *eofFound || !n) return NULL;
    bendStruct* arr = malloc(sizeof(bendStruct)*n);
    if (!arr) return NULL;
    for (uint16_t i=0; i<n; i++) {
        arr[i].bend = _parseUI16(fptr, eofFound);
        arr[i].timestamp = _parseUI16(fptr, eofFound);
        if (!(arr[i].bend)) fprintf(stderr, "WARNING: Found irregular bend value (0) at byte #%lx\n", ftell(fptr)-4);
    }
    return arr;
}


noteObject parseNoteFromFile(FILE* fptr, int* eofFound) {
    noteObject ret = {0,0,0,0,0,0,0,0,0,0,NULL};
    ret.note = _parseUI8(fptr, eofFound);
    ret.mode = _parseUI8(fptr, eofFound);
    ret.volume = _parseUI8(fptr, eofFound);
    ret.envelope = _parseUI8(fptr, eofFound);
    ret.speakerOutput = _parseUI8(fptr, eofFound);
    ret.easeInOut = _parseUI8(fptr, eofFound);
    ret.duration = _parseUI16(fptr, eofFound);
    ret.timestamp = _parseUI32(fptr, eofFound);
    ret.phase = 0;
    ret.totalBends = _parseUI16(fptr, eofFound);
    if (!(ret.totalBends)) ret.bends = NULL;
    else if (!(ret.bends = parseNbendStructs(fptr, eofFound, ret.totalBends))) *eofFound = 1;    // Force exit, even though eof may not have been found.
        
    return ret;
}

int compareTimestampNote(const void* a, const void* b) {
    const noteObject* sa = (noteObject*)a;
    const noteObject* sb = (noteObject*)b;
    return (sa->timestamp > sb->timestamp) - (sb->timestamp > sa->timestamp);
}

int compareTimestampVolume(const void* a, const void* b) {
    const volumeAE* sa = (volumeAE*)a;
    const volumeAE* sb = (volumeAE*)b;
    return (sa->timestamp > sb->timestamp) - (sb->timestamp > sa->timestamp);
}

mwvObject* parseMWVfromFile(FILE* fptr) {
    if (!fptr) return NULL;

    uint32_t tempo=0, totalNotes=0, stereo=0, bitsPerSample;
    int eofFound=0;

    bitsPerSample = _parseUI32(fptr, &eofFound);
    tempo = _parseUI32(fptr, &eofFound);
    totalNotes = _parseUI32(fptr, &eofFound);
    stereo = _parseUI32(fptr, &eofFound);
    if (eofFound) return NULL;
    if ((bitsPerSample!=8 && bitsPerSample!=16) || stereo>1) return NULL;

    noteObject* arr = malloc(sizeof(noteObject)*totalNotes);
    if (!arr) return NULL;

    for (uint32_t i=0; i<totalNotes; i++) {
        arr[i] = parseNoteFromFile(fptr, &eofFound);
        if (eofFound) {
            free(arr);
            return NULL;
        }
    }

    mwvObject* ret = malloc(sizeof(mwvObject));
    if (!ret) {
        free(arr);
        return NULL;
    }

    qsort(arr, totalNotes, sizeof(noteObject), compareTimestampNote);

    ret->bitsPerSample = bitsPerSample;
    ret->tempo = tempo;
    ret->notes = totalNotes;
    ret->stereo = stereo;
    ret->array = arr;
    return ret;
}

void secondPassForDurationConstraints(mwvObject* mwv) {
    if (!mwv) return;
    if (!(mwv->array)) return;

    uint32_t totalNotes = (mwv->notes);
    double tempo = mwv->tempo;
    double d, conv=60.0/tempo, convInv=tempo/60.0;
    noteObject note;
    uint8_t drumType, instType;

    InstrumentFont instf;

    for (uint32_t i=0; i<totalNotes; i++) {
        note = (mwv->array)[i];
        if (note.mode == I_DRUMS) {
            d = conv*(note.duration);
            drumType = note.note;
            if (drumType<D_END) {
                instf = drums[drumType];
                if (d<instf.min) {
                    (mwv->array)[i].duration = (uint16_t)(convInv*instf.min);
                } else if (d>instf.max) {
                    (mwv->array)[i].duration = (uint16_t)(convInv*instf.max);
                }
            }
        } else {
            d = conv*(note.duration);
            instType = note.mode;
            if (instType<I_DRUMS) {
                instf = instruments[instType];
                if (instf.wave) {
                    if (d<instf.min) {
                        (mwv->array)[i].duration = (uint16_t)(convInv*instf.min);
                        //printf("Extended note's duration from %gs to %gs for instrument %s\n", d, (mwv->array)[i].duration*conv, instf.name);
                    } else if (d>instf.max) {
                        (mwv->array)[i].duration = (uint16_t)(convInv*instf.max);
                    }
                }
            }
        }
    }

}

double findMaxVolumeThoroughly(mwvObject* mwv, uint64_t lastTimestamp);

mwvParseAnalytics findMaxVolume(mwvObject* mwv) {
    if (!mwv) return (mwvParseAnalytics){0, 0, 0, 0};
    if (!(mwv->array)) return (mwvParseAnalytics){0, 0, 0, 0};

    uint32_t items = mwv->notes;
    volumeAE* volArr = malloc(sizeof(volumeAE)*2*items);
    for (uint32_t i=0; i<items; i++) {
        volArr[2*i] = (volumeAE){(mwv->array)[i].timestamp, 0, (mwv->array)[i].volume};
        volArr[2*i+1] = (volumeAE){(mwv->array)[i].timestamp+(mwv->array)[i].duration, 1, (mwv->array)[i].volume};
    }
    items<<=1;
    qsort(volArr, items, sizeof(volumeAE), compareTimestampVolume);

    int64_t vol=0, maxVol=0;
    uint32_t idx=0, curTimestamp=0, idxEnd=0;
    while (idx<items) {
        curTimestamp=volArr[idxEnd=idx].timestamp;
        while (idxEnd<items && volArr[idxEnd].timestamp==curTimestamp) {
            vol+=(1-2*(volArr[idxEnd].mode))*volArr[idxEnd].volume;
            idxEnd++;
        }
        if (vol>maxVol) maxVol=vol;
        idx=idxEnd;
    }

    double realMaxVol = findMaxVolumeThoroughly(mwv, volArr[items-1].timestamp);

    mwvParseAnalytics ret = {(uint64_t)realMaxVol, (uint64_t)(volArr[items-1].timestamp), (double)realMaxVol, 0};
    free(volArr);
    ret.duration = ((double)ret.maxTimestamp*60)/(mwv->tempo);
    
    return ret;
}

double findMaxVolumeThoroughly(mwvObject* mwv, uint64_t lastTimestamp) {
    if (!mwv) return 0;
    if (!(mwv->array)) return 0;

    uint32_t totalNotes=mwv->notes, tempo=mwv->tempo;
    double maxVol=0, curVol, beatDur=60.0/tempo, t=0, dt, perc, in, out, v1, v2, v3;
    noteObject note;

    for (uint64_t i=0; i<lastTimestamp; i++) {

        t = ((double)i)*beatDur;
        curVol = 0*t;

        for (uint32_t j=0; j<totalNotes; j++) {
            note = (mwv->array)[j];
            if (i<(note.timestamp)) break;
            if (i>(note.timestamp+note.duration)) continue;
            if (!note.duration) continue;

            in = 0.0325*((int)(note.easeInOut>>4)&0xF);
            out = 0.0325*((int)(note.easeInOut)&0xF);

            dt = (i-note.timestamp)*beatDur;
            perc = (i-note.timestamp)/((double)note.duration);
            v1 = getEnvelopeValueForNote(note.mode, note.note, perc, dt, in, out);

            dt = (i-note.timestamp+0.5)*beatDur;
            perc = (i-note.timestamp+0.5)/((double)note.duration);
            v2 = getEnvelopeValueForNote(note.mode, note.note, perc, dt, in, out);

            dt = (i-note.timestamp+1)*beatDur;
            perc = (i-note.timestamp+1)/((double)note.duration);
            v3 = getEnvelopeValueForNote(note.mode, note.note, perc, dt, in, out);

            //if (v3==0 && v2==0 && v1==0) printf("Volume zeroed for instrument: %s: note %u\n", instruments[note.mode].name, note.note);

            curVol+= note.volume*((v1>=v2 && v1>=v3)?v1:((v2>=v1 && v2>=v3)?v2:v3));
        }

        if (curVol>maxVol) maxVol=curVol;
    }

    return maxVol;  // Just in case
}