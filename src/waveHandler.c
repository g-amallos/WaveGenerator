#include <stdlib.h>
#include <stdio.h>
#include "instruments.h"
#include "envelopes.h"
#include "mwvParser.h"
#include "ui.h"


void logMWVdata(int sampleRate, mwvObject* mwv, mwvParseAnalytics mwvAnalytics);


void writeHeader(FILE* fptr, int sampleRate, int stereo, int bitsPerSample, int samples) {
    uint8_t header[44] = {'R', 'I', 'F', 'F',   0, 0, 0, 0,   'W', 'A', 'V', 'E',   'f', 'm', 't', ' ',   16, 0, 0, 0,   1, 0,   0, 0,   0, 0, 0, 0,   0, 0, 0, 0,   0, 0,   0, 0,   'd', 'a', 't', 'a',   0, 0, 0, 0};
    uint8_t monoStereo = (stereo)?2:1;
    uint32_t dataSize = (bitsPerSample/8)*monoStereo*samples; 
    uint32_t sizeOfFile = dataSize+36;
    uint32_t bytesPerSec = sampleRate*monoStereo*(bitsPerSample>>3);
    uint8_t blockAlign = monoStereo*(bitsPerSample>>3);

    int i;
    for (i=0; i<4; i++) header[4+i] = (uint8_t)(((sizeOfFile >> (8*i))&0xFF));
    for (i=0; i<2; i++) header[22+i] = (uint8_t)(((monoStereo >> (8*i))&0xFF));
    for (i=0; i<4; i++) header[24+i] = (uint8_t)(((sampleRate >> (8*i))&0xFF));
    for (i=0; i<4; i++) header[28+i] = (uint8_t)(((bytesPerSec >> (8*i))&0xFF));
    for (i=0; i<2; i++) header[32+i] = (uint8_t)(((blockAlign >> (8*i))&0xFF));
    for (i=0; i<2; i++) header[34+i] = (uint8_t)(((bitsPerSample >> (8*i))&0xFF));
    for (i=0; i<4; i++) header[40+i] = (uint8_t)(((dataSize >> (8*i))&0xFF));

    for (int i=0; i<44; i++) fputc((int)(header[i]), fptr);

    //printf("Sample rate: %d, dataSize: %d, duration: %lf\n", sampleRate, dataSize, samples/(double)sampleRate);
}

void writeSampleValue(FILE* fptr, int bitsPerSample, double val) {
    if (bitsPerSample==8) {
        uint8_t conv=0;
        if (val>127) conv=255;
        else if (val<-128) conv=0;
        else conv=(uint8_t)(val-128);
        fputc(conv, fptr);
    } else if (bitsPerSample==16) {
        int16_t conv=0;
        if (val>32767) conv=32767;
        else if (val<-32768) conv=-32768;
        else conv=(int16_t)val;
        fputc(conv&0xFF, fptr);
        fputc(((conv>>8)&0xFF), fptr);
    }
}

double getDrumWave(uint8_t note, double perc, double dt) {
    switch (note) {
    case D_KICK:
        return drumKick(perc, dt);
    case D_SNARE:
        return drumSnare(perc, dt);
    case D_HIHAT:
        return drumHiHat(perc, dt);
    case D_CYMBAL:
        return drumCymbal(perc, dt);
    default:
        return 0;;
    }
}

/*
double getInstrumentWave(Instrument inst, uint8_t note, double perc, double dt) {
    if (inst==I_DRUMS) {
        if (note>=D_END) return 0;
        return drumLUT[note](perc, dt);
    } else {
        if (inst>=I_DRUMS) return 0;
        return waveLUT[instruments[inst].wave](note, dt);
    }
}
*/

double getEnvelope(Envelope env, EnvelopeStruct envs) {
    if (env>=E_END || env<0) return 0;
    return (envelopeLUT[env])(envs);
    /*
    if (dt) {}
    switch (env) {
    case HOLD_LINEAR:
        return envelopeHoldLinear(perc, in, out);
    case HOLD_TRIGONOMETRIC:
        return envelopeHoldTrig(perc, in, out);
    case EXPONENTIAL_DECAY:
        return envelopeExponential(perc);
    case EXPONENTIAL_SQUARED:
        return envelopeExpSquared(perc);
    case CUBIC_DECAY:
        return envelopeCube(perc);
    case DROP_DECAY:
        return envelopeDrop(perc);
    case HYPERBOLIC_DECAY:
        return envelopeHyperbolic(perc);
    case POLYNOMIAL_2:
        return envelopePolynomial2(perc);
    case POLYNOMIAL_4:
        return envelopePolynomial4(perc);
    default:
        return 0;
    }*/
}

int lenOfInt(int n) {
    int r=0;
    if (!n) return 1;
    if (n<0) n=0-n;
    while (n>0) {
        n/=10;
        r++;
    }
    return r;
}

void generate(FILE* fptr, int sampleRate, mwvObject* mwv, mwvParseAnalytics mwvAnalytics, int showProgressBar) {
    double duration = mwvAnalytics.duration+0.5;
    uint32_t bitsPerSample = mwv->bitsPerSample, renderedNotes=0;
    uint8_t stream, stereo=mwv->stereo;
    int samples = (int)(duration*sampleRate), totalNotes=(mwv->notes);
    //printf("Samples: %lf, parsed: %d\n", duration*sampleRate, samples);
    writeHeader(fptr, sampleRate, stereo, bitsPerSample, samples);
    double maxAmp = (1<<(bitsPerSample-1));
    double waveLeft=0, waveRight=0, convMaxAmp=maxAmp/(mwvAnalytics.dblMaxVol), t=0, tb=60.0/(mwv->tempo), t1, t2, dt, perc, in, out, val, bend=0, bendTimestamp, inverseSampleRate=1.0/sampleRate;
    noteObject note;
    bendStruct prevBend;

    uint8_t* notesFinished = calloc(totalNotes, sizeof(uint8_t));
    if (!notesFinished) return;

    UI_ProgressBar progress;
    initProgressBar(&progress, 105-lenOfInt(totalNotes), '=', ' ', '[', ']');
    uint16_t progi=0, progmod=4100, bendi, bendVal;
    
    if (showProgressBar) {    
        hideCursor();
        flushStdout();        
        printProgressBar(&progress);
        printf(" %8u/%u", 0, totalNotes);
        flushStdout();
    }

    for (int i=0; i<samples; i++) {
        t = ((double)i)/sampleRate;
        waveLeft=0, waveRight=0;

        for (int j=0; j<totalNotes; j++) {
            if (notesFinished[j]) continue;

            note = (mwv->array)[j];
            t1 = tb*note.timestamp;
            if (t1>t) break;
            t2 = tb*(note.duration+note.timestamp);
            if (t2<t || t2==t1) {
                renderedNotes += (notesFinished[j] = 1);
                //if (t1==t2) printf("\r\033[2K t1=%g, t=%g, t2=%g, tempo=%u, timestamp=%u, duration=%u, mode=%u, note=%u\n", t1, t, t2, mwv->tempo, note.timestamp, note.duration, note.mode, note.note);
                continue;
            }

            perc = (dt=(t-t1))/(t2-t1);
            in = 0.0325*((int)(note.easeInOut>>4)&0xF);
            out = 0.0325*((int)(note.easeInOut)&0xF);
            
            stream = note.speakerOutput;
            bendVal=32768;
            prevBend = (bendStruct){32768, 0};
            if (note.mode != I_DRUMS) {
                for (bendi=0; bendi<note.totalBends; bendi++) {
                    bendTimestamp = tb*note.bends[bendi].timestamp;
                    if (bendTimestamp<=dt) bendVal = note.bends[bendi].bend;
                    else if (bendTimestamp>dt) {
                        //bendVal = (uint16_t)(bendVal+((note.bends[bendi].bend-bendVal)*(dt-tb*prevBend.timestamp)/(bendTimestamp-tb*prevBend.timestamp)));
                        break;
                    }
                    prevBend = note.bends[bendi];
                }
            }
            
            bend = (bendVal-32768.0)/128.0;

            if (prevBend.bend || bend) {};

            val = note.volume*convMaxAmp*getInstrumentWaveAndEnvelope(note.mode, note.note+bend, perc, dt, in, out, inverseSampleRate, &((mwv->array)[j].phase));  //<- The correct one, when I use the notePhase
            if (stream==0 || (stream==2 && stereo)) waveLeft+=val;
            if (stereo && (stream==1 || stream==2)) waveRight+=val;
            
        }

        writeSampleValue(fptr, bitsPerSample, waveLeft);
        if (stereo) writeSampleValue(fptr, bitsPerSample, waveRight);

        if (showProgressBar) {
            if ((++progi)==progmod) {
                updateProgressBar(&progress, ((float)i/samples));
                printProgressBar(&progress);
                printf(" %8u/%u", renderedNotes, totalNotes);
                flushStdout();
                progi=0;
            }
        }
    }

    free(notesFinished);

    if (showProgressBar) {
        updateProgressBar(&progress, 1.0);
        printProgressBar(&progress);
        printf(" %8u/%u", renderedNotes, totalNotes);
        showCursor();
        flushStdout();
    }
}

int printMWVinfo(FILE* fptrIn) {
    mwvObject* mwv = parseMWVfromFile(fptrIn);
    if (!mwv || !fptrIn) return 1;
    if (!(mwv->array)) {
        freeMWVObject(mwv);
        return 1;
    }

    secondPassForDurationConstraints(mwv);
    mwvParseAnalytics mwvAnltcs = findMaxVolume(mwv);
    logMWVdata(44100, mwv, mwvAnltcs);

    freeMWVObject(mwv);
    return 0;
}


int readInMemoryMWVandGenerate(mwvObject* mwv, FILE* fptrOut, int showUI, int showProgressBar) {
    if (!mwv || !fptrOut) return 1;
    if (!(mwv->array)) {
        freeMWVObject(mwv);
        return 1;
    }
    
    uint32_t sampleRate = 44100;

    secondPassForDurationConstraints(mwv);
    mwvParseAnalytics mwvAnltcs = findMaxVolume(mwv);
    if (showUI) {
        logMWVdata(sampleRate, mwv, mwvAnltcs);
        printf("\nGenerating audio...\n");
        if (showProgressBar) putchar('\n');
    }
    
    generate(fptrOut, sampleRate, mwv, mwvAnltcs, showProgressBar);
    freeMWVObject(mwv);

    if (showUI) printf("\nGeneration is complete\n");
    return 0;
}

int readMWVandGenerate(FILE* fptrIn, FILE* fptrOut, int showUI, int showProgressBar) {
    mwvObject* mwv = parseMWVfromFile(fptrIn);
    return readInMemoryMWVandGenerate(mwv, fptrOut, showUI, showProgressBar);
}

