#include <stdio.h>
#include "instruments.h"
#include "envelopes.h"
#include "mwvParser.h"



void logInstruments(FILE* fptr) {
    if (!fptr) return;

    InstrumentFont ins;
    fprintf(fptr, "All Instruments currently loaded:\n");
    for (int i=0; i<I_DRUMS; i++) {
        ins = instruments[i];
        if (ins.name && ins.wave) {
            fprintf(fptr, "- #%d [%s]:  {w=%d, e=%d, min=%g, max=%g}\n", i, ins.name, ins.wave, ins.envelope, ins.min, ins.max);
        }
    }
}


void logDrums(FILE* fptr) {
    if (!fptr) return;

    InstrumentFont ins;
    fprintf(fptr, "All Drums currently loaded (#%d):\n", I_DRUMS);
    for (int i=0; i<D_END; i++) {
        ins = drums[i];
        if (ins.name && ins.wave) {
            fprintf(fptr, "- #%d [%s]:  {w=%d, e=%d, min=%g, max=%g}\n", i, ins.name, ins.wave, ins.envelope, ins.min, ins.max);
        }
    }
}


void logData() {
    FILE* fptr = fopen("Logs.txt", "w");
    if (!fptr) return;

    logInstruments(fptr);
    fprintf(fptr, "\n\n");
    logDrums(fptr);

    fclose(fptr);
}


void logMWVdata(int sampleRate, mwvObject* mwv, mwvParseAnalytics mwvAnalytics) {
    uint32_t tempo = mwv->tempo, totalNotes = mwv->notes, renderedNotes = 0, totalBends=0;
    double beatDuration = 60.0/tempo, totalDuration = mwvAnalytics.duration;
    noteObject note;
    uint8_t seconds=((uint32_t)totalDuration)%60, minutes=((uint32_t)totalDuration)/60, byteMult=0;
    uint64_t totalSamples = (uint64_t)(totalDuration*sampleRate);
    uint64_t bytes=44+((mwv->stereo)+1)*totalSamples*2;
    char KMGTPbytes[] = {'K', 'M', 'G', 'T', 'P'};
    double bytesSize = bytes*0.001;
    while (bytesSize>1000 && byteMult<4) {
        bytesSize/=1000;
        byteMult++;
    }

    for (uint32_t i=0; i<totalNotes; i++) {
        note = (mwv->array)[i];
        if (note.mode==I_DRUMS) {
            if (note.note<D_END) {
                if (drums[note.note].wave) renderedNotes++;
                //else printf("Ignored note with mode=DRUMS, note=%u\n", note.note);
            }
        } else if (instruments[note.mode].wave) {
            renderedNotes++;
            totalBends+=note.totalBends;
        } //else printf("Ignored note with mode=%u, note=%u\n", note.mode, note.note);
    }

    
    printf("\n# ------------------------------------------------  Audio Generation Summary  ------------------------------------------------ #\n");
    printf("|   Sample rate: %40u Hz    |    Total samples: %40lu   |\n|   Tempo: %45u BPM    |    Beat duration: %36.3f sec   |\n|   Rendering notes: %39u    |    Total notes: %42u   |\n|   Total pitch bends: %37u    |    Total duration: %35.3f sec   |\n", sampleRate, totalSamples, tempo, beatDuration, renderedNotes, totalNotes, totalBends, totalDuration);
    printf("# ----------------------------------------------------  Other Statistics  ---------------------------------------------------- #\n");
    printf("|   Duration: %43u:%02u    |    Estimated size: %36.3g %cB   |\n", minutes, seconds, bytesSize, KMGTPbytes[byteMult]);
    printf("# -----------------------------------------------------  End Of Summary  ----------------------------------------------------- #\n");
    printf("\n\nGenerating audio...\n");
}   //19+24=43, 