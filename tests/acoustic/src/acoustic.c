#include <stdio.h>
#include "karplus.h"
#include "deterministic.h"
#include "wave.h"


int guitar_karplus(FILE* fptr) {
    double duration = 5.0;
    uint32_t samples = (uint32_t)(44100*duration);
    KSString* guitar_string = create_string(220.0f, 44100, 0.997f);
    writeHeader(fptr, 44100, 0, 16, samples);

    float val;
    for (uint32_t i=0; i<samples; i++) {
        val = INT16_MAX*process_sample(guitar_string);
        writeSampleValue(fptr, 16, (double)val);
    }
    
    free_string(guitar_string);
    return 0;
}


int guitar_deterministic(FILE* fptr) {
    double duration = 5.0, srInv=1.0/44100.0;
    uint32_t samples = (uint32_t)(44100*duration);
    writeHeader(fptr, 44100, 0, 16, samples);

    double phase=0, dt, val;
    for (uint32_t i=0; i<samples; i++) {
        dt=i/44100.0;
        val = INT16_MAX*waveGuitarAcoustic(57, srInv, &phase, dt);
        writeSampleValue(fptr, 16, val);
    }
    
    return 0;
}


int guitar_current(FILE* fptr) {
    double duration = 5.0, srInv=1.0/44100.0;
    uint32_t samples = (uint32_t)(44100*duration);
    writeHeader(fptr, 44100, 0, 16, samples);

    EnvelopeStruct env={.in=0, .out=0, .perc=0};
    double phase=0, dt, val;
    for (uint32_t i=0; i<samples; i++) {
        dt=i/44100.0;
        env.perc = dt/4.0;
        val = INT16_MAX*waveGuitarAcousticCurrent(57, srInv, &phase, env);
        writeSampleValue(fptr, 16, val);
    }
    
    return 0;
}


int main() {

    FILE* fptr = fopen("test.wav", "wb");
    if (!fptr) return 1;

    int ret = guitar_current(fptr);
    
    fclose(fptr);
    return ret;
}