#include "karplus.h"




KSString* create_string(float frequency, int sample_rate, float decay) {
    KSString* s = malloc(sizeof(KSString));
    s->size = (int)(sample_rate / frequency);
    s->buffer = calloc(s->size, sizeof(float));
    s->index = 0;
    s->feedback = decay;
    s->last_out = 0.0f;
    srand(time(NULL));
    for (int i = 0; i < s->size; i++) {
        s->buffer[i] = ((float)rand() / (float)RAND_MAX) * 2.0f - 1.0f;
    }
    
    return s;
}

float process_sample(KSString* s) {
    float current_sample = s->buffer[s->index];
    float filtered = (current_sample + s->last_out) * 0.5f;
    s->buffer[s->index] = filtered * s->feedback;
    s->last_out = filtered;
    s->index = (s->index + 1) % s->size;
    return filtered;
}

void free_string(KSString* s) {
    free(s->buffer);
    free(s);
}