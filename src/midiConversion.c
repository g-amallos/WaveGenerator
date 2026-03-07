#include <stdio.h>
#include <stdint.h>
#include "midiHandler.h"
#include "instruments.h"
#include <string.h>


int isSpace(char c) {
    return (c==' ' || c=='\t' || c=='\r');
}

int applyInstrumentSettings(uint8_t midi, uint8_t mwv, float vlm) {
    if (midi>127 || vlm>10 || vlm<0) return 1;

    MidiInstrConv[midi].mwvInstrument = mwv;
    MidiInstrConv[midi].volume = vlm;
    return 0;
}

int applyDrumSettings(uint8_t midi, uint8_t mwv, float vlm) {
    if (midi>81 || midi<35 || vlm>10 || vlm<0) return 1;

    MidiDrumConv[midi-35].mwvDrum = mwv;
    MidiDrumConv[midi-35].volume = vlm;
    return 0;
}

int loadConversionSettings(const char* file) {
    FILE* fptr = fopen(file, "r");
    if (!fptr) return 1;

    uint8_t instrType=0;
    char line[256];

    while (fgets(line, sizeof(line), fptr)) {
        for (int i=0; i<256; i++) {
            if (line[i]=='\0' || line[i]=='#' || line[i]=='\n') {
                line[i]='\0';
                break;
            } else if (line[i]>='a' && line[i]<='z') line[i]^=(1<<5);
        }
        

        if (strstr(line, "[MELODIC]")) {
            instrType = 1;
            continue;
        }
        if (strstr(line, "[DRUMS]")) {
            instrType = 2;
            continue;
        }

        uint32_t midi;
        uint32_t mwv;
        float vlm;

        if (sscanf(line, " %u -> %u @ %f", &midi, &mwv, &vlm) == 3) {
            if (midi<128 && mwv<256 && vlm>=0) {
                if (instrType==1) {
                    applyInstrumentSettings(midi, mwv, vlm);
                } else if (instrType==2) {
                    applyDrumSettings(midi, mwv, vlm);
                }
            }
        }
    }

    fclose(fptr);
    return 0;
}

int getDrumIdx(uint8_t note) {
    if (note<35 || note>81) return -1;
    return note-35;
}

int getInstrIdx(uint8_t program) {
    if (program>127) return -1;
    return program;
}

NoteConversion convertNote(uint8_t channel, uint8_t program, uint8_t note, uint8_t volume) {
    NoteConversion ret;
    if (channel==9) {
        ret.mode = 255;
        int idx = getDrumIdx(note);
        if (idx==-1) {
            ret.note = 0;
            ret.volume = 0;
        } else {
            ret.note = MidiDrumConv[idx].mwvDrum;
            double v = (volume*2.0*MidiDrumConv[idx].volume);
            ret.volume = (v>=255?255:(v<=0?0:(uint8_t)v));
        }
    } else {
        int idx = getInstrIdx(program);
        if (idx==-1) {
            ret.mode = 0;
            ret.note = 0;
            ret.volume = 0;
        } else {
            ret.mode = MidiInstrConv[idx].mwvInstrument;
            ret.note = note;
            double v = (volume*1.2*MidiInstrConv[idx].volume);
            ret.volume = (v>=255?255:(v<=0?0:(uint8_t)v));
        }
    }
    return ret;
}

int updateInstrumentStats(InstrumentStats* stats, uint8_t channel, uint8_t program) {
    if (!stats) return 1;

    uint8_t idx=0;
    if (channel==9) {
        while (idx<129 && stats[idx].instrument!=128 && stats[idx].instrument!=255) idx++;
        if (idx>=129) return 1;
        stats[idx].instrument=128;
        stats[idx].mwv=255;
        stats[idx].notes++;
    } else {
        while (idx<129 && stats[idx].instrument!=program && stats[idx].instrument!=255) idx++;
        if (idx>=129) return 1;
        stats[idx].instrument=program;
        int instrIdx = getInstrIdx(program);
        if (instrIdx<0) return 1;
        stats[idx].mwv=MidiInstrConv[instrIdx].mwvInstrument;
        stats[idx].notes++;
    }
    return 0;
}


char* getMWVinstrumentName(uint8_t midiProgram) {
    if (midiProgram&0x80) return NULL;
    uint8_t mwv = MidiInstrConv[midiProgram].mwvInstrument;
    return instruments[mwv].name;
}


int printInstrumentStats(InstrumentStats* stats) {
    if (!stats) return 1;
    uint8_t idx=0;
    printf("# ---------------------------------------------  MIDI-to-MWV Conversion Summary  --------------------------------------------- #\n");
    printf("# - MIDI Instruments  - - - - - - - - - - - - - - - -  Notes  - - -  MWV Instruments  - - - - - - - - - - - - - - -  Volumes - #\n");
    while (stats[idx].instrument!=255 && idx<129) {
        if (stats[idx].instrument<128) {
            const char* str1 = MidiInstrConv[stats[idx].instrument].midiName;
            char* str2 = getMWVinstrumentName(stats[idx].instrument);
            if (!str2) str2 = "None (Ignored)";
            printf("|   [%s]%-*s  %7u   -->   [%s]%-*s (%4.2f)   |\n", str1, 45-(int)strlen(str1), "", stats[idx].notes, str2, 46-(int)strlen(str2), "", MidiInstrConv[stats[idx].instrument].volume);
        }
        else if (stats[idx].instrument==128) printf("|   [Drums]%-*s  %7u   -->   [Drums]%-*s  (N/A)   |\n", 40, "", stats[idx].notes, 41, "");
        idx++;
    }
    return 0;
}